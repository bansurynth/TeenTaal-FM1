#!/usr/bin/env python3
"""Step 2b: loudness of the tanpura's jawari groups, through the render tool (RMS over 4..16 s of a 16 s render).

The tables of tanpura/tanpura.c are indexed by the EFFECTIVE string Sa, the Sa after the register (tan.reg, on by
default, moves the strings an octave down when that stays in range). solo and level therefore set tan.reg=0 at each
effective Sa of AXIS, so the sound is the one the table describes.

  solo    each group alone (the other strings muted) at values 1..6 and each Sa of AXIS: prints GROUP_DB
  level   all groups at value 4 at each Sa of AXIS: prints LEVEL_DB, to put value 4 at the anchor (TANPURA_LEVEL)
  tutti   all groups at the same value 1..6, at the player's Sa (register on) and at AXIS (register off): prints the RMS
          in dBFS and its spread across the values (target: below 0.5 dB)

solo and level print the new table: the current table plus the residual measured against it. The value-4 rows of
GROUP_DB are the reference and keep their values (residual 0). The script rebuilds build-host/render first.

  ~/.venvs/teentaal/bin/python tools/reference/level_grid.py solo|level|tutti
"""
import os, re, subprocess, sys, tempfile
import numpy as np
from scipy.io import wavfile
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
RENDER = os.path.join(ROOT, "build-host", "render")
TANPURA_C = os.path.join(ROOT, "tanpura", "tanpura.c")
AXIS = [-1900, -1500, -1000, -500, 0, 700]           # effective string Sa, as LEVEL_SA
NOMINAL = [-1900, -1500, -1000, -600, -300, 0, 700]  # the player's Sa with the register on (from -600 up: -1200)
REG_LOWEST = -1800                                    # REG_LOWEST_CENTS, tanpura/tanpura.h
VALUES = [1, 2, 3, 4, 5, 6]
REF_VALUE = 4
ANCHOR_DBFS = -23.5
FS = 44117.647
# in the order of the group ids (TANPURA_G_*); the strings are muted with tan.volN=0. EXTRA is off by default (its string
# is not run), so it needs tan.extra (SW_PA = 7)
GROUPS = [
    ("FIRST", 0, ["tan.vol1=0", "tan.vol2=0", "tan.vol3=0"], []),
    ("EXTRA", 1, ["tan.vol0=0", "tan.vol1=0", "tan.vol2=0", "tan.vol3=0"], ["tan.extra=7"]),
    ("SA", 2, ["tan.vol0=0", "tan.vol3=0"], []),
    ("KHARAJ", 3, ["tan.vol0=0", "tan.vol1=0", "tan.vol2=0"], []),
]
RE_PEAK = re.compile(r"peak (-?[\d.]+) dBFS, (\d+) clipped")

def nums(text):
    return [float(v.strip().rstrip("f")) for v in text.split(",")]

def c_row(values):
    return "{" + ", ".join(f"{round(v, 1) + 0.0:.1f}f" for v in values) + "}"

def effective_sa(nominal):
    """the string Sa of a nominal Sa with the register on (tanpura/tanpura.c reg_offset)"""
    return nominal - 1200 if nominal - 1200 >= REG_LOWEST else nominal

def read_tables():
    """LEVEL_DB (per Sa) and GROUP_DB (per group, value and Sa) as they stand in tanpura/tanpura.c"""
    src = open(TANPURA_C).read()
    if nums(re.search(r"LEVEL_SA\[6\] = \{([^}]*)\}", src).group(1)) != AXIS:
        sys.exit("LEVEL_SA in tanpura.c does not match AXIS")
    level = nums(re.search(r"LEVEL_DB\[6\] = \{([^}]*)\}", src).group(1))
    block = src[src.index("GROUP_DB[TANPURA_NGRP]"):]
    block = block[:block.index("\n};")]
    rows = [nums(r) for r in re.findall(r"\{([^{}]*)\}", block)]
    if len(rows) != len(GROUPS) * len(VALUES):
        sys.exit("GROUP_DB in tanpura.c has an unexpected shape")
    group = [rows[g * len(VALUES):(g + 1) * len(VALUES)] for g in range(len(GROUPS))]
    return {"level": level, "group": group}

def measure(events):
    """(RMS dBFS over 4..16 s, peak dBFS and clipped samples of the whole 16 s render), left channel"""
    with tempfile.TemporaryDirectory() as d:
        w = os.path.join(d, "x.wav")
        out = subprocess.run([RENDER, w, "16"] + ["0:" + e for e in events], check=True, capture_output=True,
                             text=True).stdout
        _, x = wavfile.read(w)
    peak, clipped = RE_PEAK.search(out).groups()
    x = x[:, 0].astype(np.float64) / 2.0 ** 31        # scipy reads 24-bit PCM as int32, full scale 2^31
    seg = x[int(4.0 * FS):int(16.0 * FS)]
    return 20 * np.log10(np.sqrt(np.mean(seg ** 2)) + 1e-12), float(peak), int(clipped)

def run_solo():
    current = read_tables()["group"]
    rms = {}
    for name, gid, mute, extra in GROUPS:
        for sa in AXIS:
            for v in VALUES:
                rms[gid, sa, v] = measure([f"sa={sa}", "tan.reg=0", "tan.on=1"] + mute + extra
                                          + [f"tan.jawari{gid}={v}"])[0]
                print(f"{name:7s} Sa {sa:6d} value {v}: {rms[gid, sa, v]:7.2f} dBFS", file=sys.stderr)
    new = []
    for gid, (name, _, _, _) in enumerate(GROUPS):
        worst = max(abs(rms[gid, sa, REF_VALUE] - rms[gid, sa, v]) for sa in AXIS for v in VALUES)
        print(f"{name}: largest residual {worst:.2f} dB", file=sys.stderr)
        new.append([[round(current[gid][v - 1][i] + rms[gid, sa, REF_VALUE] - rms[gid, sa, v], 1) + 0.0
                     for i, sa in enumerate(AXIS)] for v in VALUES])
    print("static const float GROUP_DB[TANPURA_NGRP][TANPURA_JAWARI_MAX][6] = {")
    for (name, _, _, _), rows in zip(GROUPS, new):
        print(f"    {{   /* {name} */")
        for row in rows:
            print(f"        {c_row(row)},")
        print("    },")
    print("};")

def run_level():
    level = read_tables()["level"]
    group_events = [f"tan.jawari{g}={REF_VALUE}" for g in range(len(GROUPS))]
    new = []
    for i, sa in enumerate(AXIS):
        rms, peak, clipped = measure([f"sa={sa}", "tan.reg=0", "tan.on=1"] + group_events)
        delta = ANCHOR_DBFS - rms
        new.append(round(level[i] + delta, 1) + 0.0)
        print(f"Sa {sa:6d}: value {REF_VALUE} RMS {rms:7.2f} dBFS, peak {peak:6.1f} -> {peak + delta:6.1f} dBFS "
              f"after LEVEL_DB, {clipped} clipped", file=sys.stderr)
    print(f"static const float LEVEL_DB[6] = {c_row(new)};")

def run_tutti():
    cases = [(sa, effective_sa(sa), "tan.reg=1") for sa in NOMINAL] + [(sa, sa, "tan.reg=0") for sa in AXIS]
    print("sa (effective)        RMS dBFS for values 1..6                  spread  value 4 vs anchor  peak")
    for sa, eff, reg in cases:
        results = [measure([f"sa={sa}", "tan.on=1", reg] + [f"tan.jawari{g}={v}" for g in range(len(GROUPS))])
                   for v in VALUES]
        rms = [r[0] for r in results]
        peak = max(r[1] for r in results)
        clipped = sum(r[2] for r in results)
        print(f"{sa:6d} ({eff:6d}): " + " ".join(f"{x:7.2f}" for x in rms)
              + f"   {max(rms) - min(rms):5.2f} dB   {rms[VALUES.index(REF_VALUE)] - ANCHOR_DBFS:+6.2f} dB"
              + f"   {peak:6.1f} dBFS, {clipped} clipped")

if __name__ == "__main__":
    modes = {"solo": run_solo, "level": run_level, "tutti": run_tutti}
    if len(sys.argv) != 2 or sys.argv[1] not in modes:
        sys.exit(__doc__)
    subprocess.run(["make", "-s", "build-host/render"], cwd=ROOT, check=True)
    modes[sys.argv[1]]()
