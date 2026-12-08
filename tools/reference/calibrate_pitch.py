#!/usr/bin/env python3
"""Calibrate the tanpura's contact pitch against its rendered fundamental.

Build first: make build-host/pitch_probe
Measure representative configurations: python3 tools/reference/calibrate_pitch.py
Regenerate the firmware tables:
  python3 tools/reference/calibrate_pitch.py --generate --jobs 4
  python3 tools/reference/calibrate_pitch.py --generate --upper --jobs 4
Generate the high-resolution jawari-4 overlay:
  python3 tools/reference/calibrate_pitch.py --generate --jawari4 --jobs 4
Generate the high-resolution jawari-2 overlay:
  python3 tools/reference/calibrate_pitch.py --generate --jawari2 --jobs 4

Regenerate only selected jawari columns:
  python3 tools/reference/calibrate_pitch.py --generate --jawari-values 1 6 --jobs 16

The probe renders the same string, body and output filters used by the firmware.
The pitch is the power-weighted centroid within 80 cents of the requested
fundamental, averaged over the first 4 seconds after a pluck. That window
contains only the first pluck, which avoids choosing an arbitrary peak when the
jawari splits the fundamental into nearby components, and it does not depend on
a window that falls in the decaying tail.
"""
import argparse
from concurrent.futures import FIRST_COMPLETED, ProcessPoolExecutor, wait
import hashlib
import json
import math
import os
from pathlib import Path
import re
import subprocess
import tempfile
from typing import Union

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
PROBE = ROOT / "build-host" / "pitch_probe"
STANDARD_SA = (-1900, -1800, -1700, -1600, -1500, -1400, -1300, -1200, -1100, -1000, -900, -800, -700,
               -600, -500, -400, -300, -200, -100, 0, 100, 200, 300, 400, 500, 600, 700)
JAWARI = (1, 2, 3, 4, 5, 6)  # 4..9 mm, each calibrated on its own; the firmware indexes the columns directly
SHIFTS = (-200, 0, 200)
PREVIEW_NOTES = tuple(range(-3100, 701, 100))  # the FX pluck: F2..G4 at offsets -1200..0 (ui_pluck_cents), within these rows
UPPER_SWARAS = tuple(range(11, 18))
TABLES = (
    ("PITCH_FIRST", "first", tuple(range(18))),
    ("PITCH_STEEL", "sa", SHIFTS),
    ("PITCH_KHARAJ", "kharaj", SHIFTS),
    ("PITCH_PREVIEW", "preview", PREVIEW_NOTES),
)
UPPER_TABLES = (
    ("PITCH_FIRST_FLAT", "first_flat", UPPER_SWARAS),
    ("PITCH_FIRST_SHARP", "first_sharp", UPPER_SWARAS),
)
MEASURE_SECONDS = 4.0  # the first pluck only: it ends near 2.5 s and the second starts near 5 s
FAIL_CENTS = 0.1  # strings: the target itself; a configuration above it stops the generation, see DECISIONS.md
PREVIEW_FAIL_CENTS = 0.5  # FX plucks: the centroid still sees their transients, see DECISIONS.md
MAX_PROBES = 6
TABLE_SCALE = 100  # the int16 tables hold the correction in 0.01 cent
JAWARI_OVERLAY_TABLE_SCALE = 10000  # high-resolution overlays hold the correction in 0.0001 cent
TUNING_EQUAL = 0
JAWARI_OVERLAY_FAIL_CENTS = 0.01
STOP_CENTS = 0.05  # a correction this close to the target ends the search early
SCAN_RANGE = 0.3  # cents of correction scanned around the secant estimate, at table resolution
WIDE_SCAN_RANGE = 1.5  # wider fallback, only for cells that still exceed their limit after SCAN_RANGE
BROAD_SCAN_RANGE = 8.0  # last resort for the FX cells whose residual is not smooth, see DECISIONS.md
BROAD_SCAN_STEP = 0.05


def fail_limit(kind, string_limit=FAIL_CENTS):
    return PREVIEW_FAIL_CENTS if kind == "preview" else string_limit


def within_limit(residual, kind, string_limit=FAIL_CENTS, strict=False):
    limit = fail_limit(kind, string_limit)
    return abs(residual) <= limit if strict else round(abs(residual), 2) <= limit


def firmware_correction(cents, table_scale=TABLE_SCALE):
    # Match the float32 multiplication performed by the firmware table lookup.
    return float(np.float32(np.float32(1.0 / table_scale) * np.float32(round(cents * table_scale))))


def render_pitch(sa, jawari, kind, selection, offset=0, fine=0, a4=4400,
                 correction: Union[str, float] = "auto",
                 xc_offset_um=0, temperament=TUNING_EQUAL):
    args = [
        str(PROBE), str(sa), str(jawari), kind, str(selection), str(fine), str(a4),
        str(correction), str(MEASURE_SECONDS), str(offset), str(xc_offset_um), str(temperament),
    ]
    result = subprocess.run(args, stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=False)
    if result.returncode:
        raise RuntimeError(f"{' '.join(args)} failed: {result.stderr.decode(errors='replace').strip()}")
    data = np.frombuffer(result.stdout, dtype=np.float32)
    if len(data) < 4:
        raise RuntimeError(f"{' '.join(args)} returned incomplete audio")
    target, applied, fs = (float(value) for value in data[:3])
    samples = data[3::2].astype(np.float64)
    fs *= 0.5
    if not (math.isfinite(target) and target > 0 and math.isfinite(applied) and len(samples) > 0):
        raise RuntimeError(f"{' '.join(args)} returned invalid metadata")
    n = len(samples)
    nfft = 1 << (4 * n - 1).bit_length()
    spectrum = np.abs(np.fft.rfft(samples * np.hanning(n), n=nfft)) ** 2
    freqs = np.fft.rfftfreq(nfft, 1.0 / fs)
    band = (freqs >= target * 2.0 ** (-80.0 / 1200.0)) & (freqs <= target * 2.0 ** (80.0 / 1200.0))
    power = spectrum[band]
    total = float(np.sum(power))
    if not math.isfinite(total) or total <= 0.0:
        raise RuntimeError(f"{' '.join(args)} returned silence or non-finite audio near {target:.3f} Hz")
    centre = float(np.sum(freqs[band] * power) / total)
    return applied, 1200.0 * math.log2(centre / target)


def calibrate(job, table_scale=TABLE_SCALE, string_limit=FAIL_CENTS, strict_limit=False,
              temperament=TUNING_EQUAL):
    table, row, sa_index, jawari_index, sa, jawari, kind, selection, offset = job
    measured = {}
    decimals = len(str(table_scale)) - 1
    stop_cents = string_limit if strict_limit and kind != "preview" else STOP_CENTS

    def error_at(correction):
        correction = round(correction, decimals)
        if correction not in measured:
            _, measured[correction] = render_pitch(sa, jawari, kind, selection, offset,
                                                   correction=firmware_correction(correction, table_scale),
                                                   temperament=temperament)
        return measured[correction]

    def best():
        return min(measured, key=lambda value: abs(measured[value]))

    def secant_pair():
        # The residual jumps by a few tenths of a cent, so two points on the same side of zero can
        # give a poor slope. Use the points nearest zero on each side when both exist.
        above = min((c for c in measured if measured[c] > 0), key=lambda c: measured[c], default=None)
        below = min((c for c in measured if measured[c] < 0), key=lambda c: -measured[c], default=None)
        if above is not None and below is not None:
            return above, measured[above], below, measured[below]
        first, second = sorted(measured, key=lambda c: abs(measured[c]))[:2]
        return first, measured[first], second, measured[second]

    correction = 0.0
    for _ in range(MAX_PROBES):
        error = error_at(correction)
        if abs(error) <= stop_cents:
            break
        if len(measured) == 1:
            proposal = correction + error
        else:
            c1, e1, c2, e2 = secant_pair()
            slope = (e2 - e1) / (c2 - c1)
            if not -50.0 < slope < -0.1:
                slope = -1.0
            proposal = c1 - e1 / slope
        correction = round(proposal, 2)
        if correction in measured:
            break
    # The measured centroid jumps by a few tenths of a cent over 0.05 cent of correction (a mode
    # enters or leaves the truncated series), so the secant may not reach a zero. Scan the table
    # resolution around the best estimate, nearest first, and keep the smallest error.
    def scan(centre, half_width, step=1.0 / table_scale, stop=stop_cents):
        steps = round(half_width / step)
        for delta in sorted((k * step for k in range(-steps, steps + 1)), key=abs):
            if abs(measured[best()]) <= stop:
                return
            error_at(round(centre + delta, decimals))

    centre = best()
    scan(centre, SCAN_RANGE)
    if not within_limit(measured[best()], kind, string_limit, strict_limit):
        # The residual is not monotonic in the correction, so a zero can lie further away.
        scan(centre, WIDE_SCAN_RANGE)
    if not within_limit(measured[best()], kind, string_limit, strict_limit):
        # FX previews jump by several tenths of a cent between neighbouring table steps:
        # a coarser sweep over a wider range finds a configuration inside the gate.
        scan(centre, BROAD_SCAN_RANGE, BROAD_SCAN_STEP, stop=fail_limit(kind, string_limit))
    chosen = best()
    return table, row, sa_index, jawari_index, chosen, measured[chosen]


def calibration_jobs(tables=TABLES):
    for name, kind, selections in tables:
        for row, value in enumerate(selections):
            for sa_index, sa in enumerate(STANDARD_SA):
                for jawari_index, jawari in enumerate(JAWARI):
                    probe_kind = "first" if kind in ("first_flat", "first_sharp") else kind
                    selection = value if probe_kind in ("first", "preview") else 0
                    offset = (-200 if kind == "first_flat" else 200 if kind == "first_sharp" else
                              value if kind in ("sa", "kharaj") else 0)
                    yield (name, row, sa_index, jawari_index, sa, jawari, probe_kind, selection, offset)


def save_cache(path, cache):
    with tempfile.TemporaryDirectory(prefix="pitch-cache-", dir=path.parent) as directory:
        temporary = Path(directory) / path.name
        temporary.write_text(json.dumps(cache, sort_keys=True), encoding="utf-8")
        os.replace(temporary, path)


def existing_tables(path, specs):
    if not path.is_file():
        raise RuntimeError(f"selective calibration needs an existing table to preserve other jawari columns: {path}")
    text = path.read_text(encoding="utf-8")
    tables = {}
    for name, _, selections in specs:
        match = re.search(
            rf"static const int16_t {re.escape(name)}\[[^\n]*\] = \{{(.*?)^\}};",
            text, re.MULTILINE | re.DOTALL)
        if not match:
            raise RuntimeError(f"cannot find {name} in existing calibration table {path}")
        body = re.sub(r"/\*.*?\*/", "", match.group(1), flags=re.DOTALL)
        values = np.fromstring(body.replace("{", " ").replace("}", " ").replace(",", " "), sep=" ",
                               dtype=np.int16)
        shape = (len(selections), len(STANDARD_SA), len(JAWARI))
        if values.size != math.prod(shape):
            raise RuntimeError(f"{name} in {path} has {values.size} values; expected {math.prod(shape)}")
        tables[name] = values.reshape(shape)
    return tables


def generate(output, jobs, cache_path, upper=False, jawari4=False, jawari2=False, jawari_values=None):
    fixed_overlay = jawari2 or jawari4
    precise = fixed_overlay
    selected_jawari = 2 if jawari2 else 4 if jawari4 else None
    overlay = f"jawari{selected_jawari}" if fixed_overlay else None
    if jawari_values and fixed_overlay:
        raise ValueError("selective jawari columns cannot be combined with a high-resolution overlay")
    specs = TABLES + UPPER_TABLES if precise else UPPER_TABLES if upper else TABLES
    table_scale = JAWARI_OVERLAY_TABLE_SCALE if precise else TABLE_SCALE
    string_limit = JAWARI_OVERLAY_FAIL_CENTS if precise else FAIL_CENTS
    strict_limit = precise
    temperament = TUNING_EQUAL
    if jawari_values:
        tables = existing_tables(output, specs)
    else:
        tables = {}
        for name, _, selections in specs:
            shape = (len(selections), len(STANDARD_SA)) if fixed_overlay else (
                len(selections), len(STANDARD_SA), len(JAWARI))
            tables[name] = np.empty(shape, dtype=np.int32 if precise else np.int16)
    work = list(calibration_jobs(specs))
    if fixed_overlay:
        work = [job for job in work if job[5] == selected_jawari]
    elif jawari_values:
        work = [job for job in work if job[5] in jawari_values]
    signature = hashlib.sha256(PROBE.read_bytes()).hexdigest()
    cache = {
        "version": 11, "probe": signature, "numpy": np.__version__, "scale": table_scale,
        "jawari": selected_jawari, "profile": overlay or "standard", "temperament": temperament,
        "jawari_values": list(jawari_values) if jawari_values else None,
        "results": {},
    }
    if cache_path:
        cache_path.parent.mkdir(parents=True, exist_ok=True)
        if cache_path.exists():
            saved = json.loads(cache_path.read_text(encoding="utf-8"))
            if any(saved.get(key) != cache[key] for key in
                   ("version", "probe", "numpy", "scale", "jawari", "profile", "temperament", "jawari_values")):
                raise RuntimeError(f"calibration cache does not match the probe or NumPy: {cache_path}")
            cache = saved
    done = 0
    worst = 0.0
    remaining = []
    failed = []
    for job in work:
        key = "|".join(str(value) for value in job)
        if key in cache["results"] and within_limit(
                cache["results"][key][1], job[6], string_limit, strict_limit):
            value, residual = cache["results"][key]
            table, row, sa_index, jawari_index = job[:4]
            if fixed_overlay:
                tables[table][row, sa_index] = int(round(table_scale * value))
            else:
                tables[table][row, sa_index, jawari_index] = int(round(table_scale * value))
            worst = max(worst, abs(residual))
            done += 1
        else:
            remaining.append(job)
    print(f"Calibrating {len(work)} string configurations with {jobs} workers ({done} cached)", flush=True)
    with ProcessPoolExecutor(max_workers=jobs) as pool:
        pending = {}
        todo = iter(remaining)
        for _ in range(min(2 * jobs, len(remaining))):
            job = next(todo)
            pending[pool.submit(calibrate, job, table_scale, string_limit, strict_limit,
                                temperament)] = job
        while pending:
            finished, _ = wait(pending, return_when=FIRST_COMPLETED)
            for future in finished:
                job = pending.pop(future)
                table, row, sa_index, jawari_index, value, residual = future.result()
                worst = max(worst, abs(residual))
                if not within_limit(residual, job[6], string_limit, strict_limit):
                    failed.append((job, residual))
                quantized = int(round(table_scale * value))
                bounds = (-2147483648, 2147483647) if precise else (-32768, 32767)
                if not bounds[0] <= quantized <= bounds[1]:
                    raise RuntimeError(f"pitch correction outside table range: {table} {value}")
                if fixed_overlay:
                    tables[table][row, sa_index] = quantized
                else:
                    tables[table][row, sa_index, jawari_index] = quantized
                cache["results"]["|".join(str(item) for item in job)] = [value, residual]
                done += 1
                if cache_path and done % 100 == 0:
                    save_cache(cache_path, cache)
                if done % 250 == 0 or done == len(work):
                    print(f"  {done}/{len(work)}", flush=True)
                next_job = next(todo, None)
                if next_job is not None:
                    pending[pool.submit(calibrate, next_job, table_scale, string_limit, strict_limit,
                                        temperament)] = next_job
    if cache_path:
        save_cache(cache_path, cache)
    if failed:
        for job, residual in failed[:20]:
            print(f"  not converged: {job} residual {residual:+.2f} cents", flush=True)
        raise RuntimeError(f"{len(failed)} configurations exceed their limit "
                           f"({string_limit} cent strings, {PREVIEW_FAIL_CENTS} cent previews); tables not written")

    if fixed_overlay:
        if selected_jawari is None:
            raise RuntimeError("jawari overlay selected without a jawari value")
        suffix = f"_J{selected_jawari}"
        lines = [
            f"/* Generated by tools/reference/calibrate_pitch.py --generate --{overlay}.",
            " * Audible fundamental, power-weighted average over 0-4 s after a pluck.",
            f" * Corrections are in 0.0001 cent and apply only to jawari {selected_jawari} "
            f"({selected_jawari + 3} mm). */",
            "#pragma once",
            "#include <stdint.h>",
            '#include "pitch_coefs.h"',
            '#include "pitch_upper_coefs.h"',
            f"#define PITCH_JAWARI{selected_jawari}_SCALE {table_scale}",
            "",
        ]
    else:
        lines = [
            "/* Generated by tools/reference/calibrate_pitch.py --generate.",
            " * Audible fundamental, power-weighted average over 0-4 s after a pluck. Values are 0.01 cent.",
            " * Audible fundamental, power-weighted average over 0-4 s after a pluck.",
            " * Columns are jawari 1..6 (4..9 mm), each calibrated; the firmware indexes them directly.",
        ]
        if upper:
            lines += [
                " * Fixed string geometry, pitch shifted by -200 or +200 cents.",
                " * Regenerate with --generate --upper. */",
                "#pragma once",
                '#include "pitch_coefs.h"',
                f"#define PITCH_FIRST_SHIFT_START {UPPER_SWARAS[0]}",
                f"#define PITCH_FIRST_SHIFT_N {len(UPPER_SWARAS)}",
                "",
            ]
        else:
            lines += [
                " */",
                "#pragma once",
                "#include <stdint.h>",
                "",
                f"#define PITCH_STANDARD_SA_N {len(STANDARD_SA)}",
                f"#define PITCH_JAWARI_N {len(JAWARI)}",
                f"#define PITCH_FIRST_N {len(TABLES[0][2])}",
                f"#define PITCH_SHIFT_N {len(SHIFTS)}",
                f"#define PITCH_PREVIEW_N {len(PREVIEW_NOTES)}",
                "static const float PITCH_STANDARD_SA[PITCH_STANDARD_SA_N] = {" +
                ", ".join(f"{value}.0f" for value in STANDARD_SA) + "};",
                "",
            ]
    for name, _, selections in specs:
        table = tables[name]
        row_count = ("PITCH_FIRST_SHIFT_N" if name in ("PITCH_FIRST_FLAT", "PITCH_FIRST_SHARP") else
                     "PITCH_FIRST_N" if name == "PITCH_FIRST" else
                     "PITCH_PREVIEW_N" if name == "PITCH_PREVIEW" else "PITCH_SHIFT_N")
        if fixed_overlay:
            lines.append(f"static const int32_t {name}{suffix}[{row_count}][PITCH_STANDARD_SA_N] = {{")
        else:
            lines.append(f"static const int16_t {name}[{row_count}][PITCH_STANDARD_SA_N][PITCH_JAWARI_N] = {{")
        for row, value in enumerate(selections):
            lines.append(f"    {{ /* {value:+d} */")
            if fixed_overlay:
                values = ", ".join(f"{int(table[row, sa_index]):6d}" for sa_index in range(len(STANDARD_SA)))
                lines.append(f"        {values},")
            else:
                for sa_index in range(len(STANDARD_SA)):
                    values = ", ".join(f"{int(value):4d}" for value in table[row, sa_index])
                    lines.append(f"        {{{values}}},")
            lines.append("    },")
        lines.extend(("};", ""))
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="pitch-tables-", dir=output.parent) as directory:
        temporary = Path(directory) / output.name
        temporary.write_text("\n".join(lines), encoding="utf-8")
        os.replace(temporary, output)
    print(f"Wrote {output}; largest grid-point residual {worst:.2f} cents")


def measure_examples():
    cases = (
        ("G3 normal Sa", -500, 4, "sa", 0, 0, 4400),
        ("G3 as upper Ma", 200, 4, "first", 17, 0, 4400),
        ("E3 upper Ma", -800, 6, "first", 17, 0, 4400),
        ("F2 Pa", -1900, 4, "first", 7, 0, 4400),
        ("G4 kharaj", 700, 6, "kharaj", 0, 0, 4400),
        ("G3 first +37", -500, 4, "first", 7, 37, 4400),
        ("G3 Sa A415", -500, 4, "sa", 0, 0, 4150),
        ("G3 Sa A466", -500, 4, "sa", 0, 0, 4660),
        ("G3 preview", -500, 6, "preview", -500, 0, 4400),
    )
    failed = False
    for name, sa, jawari, kind, selection, fine, a4 in cases:
        applied, error = render_pitch(sa, jawari, kind, selection, fine=fine, a4=a4)
        print(f"{name:18s}: {error:+7.2f} cents (correction {applied:+6.2f})")
        failed |= not within_limit(error, kind)
    return int(failed)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--generate", action="store_true", help="regenerate the C calibration tables")
    parser.add_argument("--upper", action="store_true",
                        help="generate fixed-geometry fine-tuning tables for the highest first-string notes")
    parser.add_argument("--jawari4", action="store_true",
                        help="generate a 0.0001-cent overlay for jawari 4 only")
    parser.add_argument("--jawari2", action="store_true",
                        help="generate a 0.0001-cent overlay for jawari 2 only")
    parser.add_argument("--jawari-values", metavar="N", type=int, nargs="+", choices=range(1, 7),
                        help="regenerate only these jawari columns; preserve all others from the existing table")
    parser.add_argument("--jobs", type=int, default=4, help="parallel calibration workers (default: 4)")
    parser.add_argument("--output", type=Path, help="output header (default: tanpura/pitch[_upper]_coefs.h)")
    parser.add_argument("--cache", type=Path, help="resume a calibration using this intermediate cache")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    if args.upper and not args.generate:
        parser.error("--upper requires --generate")
    if sum((args.jawari2, args.jawari4)) > 1:
        parser.error("--jawari2 and --jawari4 cannot be combined")
    if (args.jawari2 or args.jawari4) and (not args.generate or args.upper):
        parser.error("high-resolution tables require --generate and cannot be combined with --upper")
    if args.jawari_values and (args.jawari2 or args.jawari4):
        parser.error("--jawari-values cannot be combined with a high-resolution overlay")
    if args.jawari_values and len(set(args.jawari_values)) != len(args.jawari_values):
        parser.error("--jawari-values must not contain duplicates")
    if args.jawari_values and not args.generate:
        parser.error("--jawari-values requires --generate")
    if not PROBE.is_file():
        parser.error("build the calibration probe first: make build-host/pitch_probe")
    if args.generate:
        default_output = ("pitch_jawari2_coefs.h" if args.jawari2 else
                          "pitch_jawari4_coefs.h" if args.jawari4 else
                          "pitch_upper_coefs.h" if args.upper else "pitch_coefs.h")
        output = args.output or ROOT / "tanpura" / default_output
        jawari_values = tuple(sorted(args.jawari_values)) if args.jawari_values else None
        generate(output, args.jobs, args.cache, upper=args.upper, jawari4=args.jawari4, jawari2=args.jawari2,
                 jawari_values=jawari_values)
        return 0
    return measure_examples()


if __name__ == "__main__":
    raise SystemExit(main())
