#!/usr/bin/env python3
"""Check tanpura pitches for all six calibrated jawari values (1..6).

The +0.5 mm THREAD POS grid is calibrated against 7-limit Just Intonation and cross-checked in equal and Pythagorean tunings.
Only the reference temperament is gated; other-temperament results are diagnostics because their notes fall
between the 7-limit calibration nodes.
Random cases with Sa between grid points are off-grid: their worst errors are reported as declared limits
(DECISIONS.md) and do not fail the run.

Run after building the probe: python3 tools/reference/verify_pitch.py --jobs 4
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import itertools
import random

from calibrate_pitch import TUNING_JUST7, render_pitch

LIMIT_CENTS = 0.1
PREVIEW_LIMIT_CENTS = 0.5  # FX plucks: the centroid still sees their transients, see DECISIONS.md
JAWARI_VALUES = (1, 2, 3, 4, 5, 6)


def limit(kind, strict_overlay=False, thread_pos05=False):
    strict = strict_overlay or (thread_pos05 and kind == "first")
    return PREVIEW_LIMIT_CENTS if kind == "preview" else 0.01 if strict else LIMIT_CENTS


def exceeds(item, strict_overlay=False, thread_pos05=False):
    strict = strict_overlay or (thread_pos05 and item[2][0] == "first")
    return (item[0] if strict else round(item[0], 2)) > limit(item[2][0], strict_overlay, thread_pos05)


def cases(jawari_values=JAWARI_VALUES, thread_pos=0, thread_pos05=False, temperament=0):
    rng = random.Random(20261120)
    kinds = (("first", 500),) if thread_pos05 else (
        ("first", 500), ("sa", 200), ("kharaj", 200), ("preview", 200))
    for kind, count in kinds:
        for _ in range(count):
            sa, jawari = rng.randint(-1900, 700), rng.choice(jawari_values)
            selection = rng.randrange(18) if kind == "first" else rng.randrange(-31, 8) * 100 if kind == "preview" else 0
            fine = 0 if kind == "preview" else rng.randint(-50, 50)
            a4 = rng.choice((4150, 4320, 4400, 4460, 4660, rng.randint(4150, 4660)))
            yield kind, sa, jawari, selection, fine, a4, thread_pos, temperament

    if not thread_pos05:
        sas = (-1900, -1800, -1200, -500, 0, 350, 500, 600, 700)
        tuning = ((-50, 4150), (-50, 4400), (-43, 4460), (0, 4400), (50, 4400), (50, 4660))
        for sa, jawari, swara, (fine, a4) in itertools.product(
                sas, jawari_values, (0, 10, 11, 12, 16, 17), tuning):
            yield "first", sa, jawari, swara, fine, a4, thread_pos, temperament


def measure(case):
    kind, sa, jawari, selection, fine, a4, thread_pos, temperament = case
    _, error = render_pitch(sa, jawari, kind, selection, fine=fine, a4=a4,
                            thread_pos=thread_pos, temperament=temperament)
    return abs(error), error, case


def all_note_cases(jawari_values=JAWARI_VALUES, thread_pos=0, thread_pos05=False, temperament=0):
    for sa, jawari in itertools.product(range(-1900, 701, 100), jawari_values):
        for swara in range(18):
            yield "first", sa, jawari, swara, 0, 4400, thread_pos, temperament
        if not thread_pos05:
            yield "sa", sa, jawari, 0, 0, 4400, thread_pos, temperament
            yield "kharaj", sa, jawari, 0, 0, 4400, thread_pos, temperament
    if not thread_pos05:
        for sa, jawari, note in itertools.product(range(-1900, 701, 100), jawari_values,
                                                   range(-3100, 701, 100)):
            yield "preview", sa, jawari, note, 0, 4400, thread_pos, temperament


def report(results, title, strict_overlay=False, thread_pos05=False):
    print(title)
    for kind in ("first", "sa", "kharaj", "preview"):
        group = [item for item in results if item[2][0] == kind]
        if group:
            print(f"{kind:8s} {len(group):4d} cases; max {max(item[0] for item in group):.3f} cents; "
                  f"{sum(exceeds(item, strict_overlay, thread_pos05) for item in group)} above "
                  f"{limit(kind, strict_overlay, thread_pos05)} cents")
    outliers = sorted((item for item in results if exceeds(item, strict_overlay, thread_pos05)), reverse=True)
    for _, error, case in outliers[:40]:
        print(f"  {error:+.2f} cents: {case}")
    if len(outliers) > 40:
        print(f"  ... {len(outliers) - 40} more")


def breakdown(results, key, label):
    worst = {}
    for item in results:
        value = key(item[2])
        if value is not None:
            worst[value] = max(worst.get(value, 0.0), item[0])
    print(f"worst by {label}: " + " ".join(f"{value}={worst[value]:.2f}" for value in sorted(worst)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=int, default=4, help="parallel probe processes (default: 4)")
    overlays = parser.add_mutually_exclusive_group()
    overlays.add_argument("--jawari2", action="store_true",
                          help="verify the jawari-2 overlay against the strict 0.01-cent string grid gate")
    overlays.add_argument("--jawari4", action="store_true",
                          help="verify the jawari-4 overlay against the strict 0.01-cent string grid gate")
    overlays.add_argument("--thread-pos05", action="store_true",
                          help="verify the +0.5 mm thread-position grid against the strict 0.01-cent string gate")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    selected_jawari = 2 if args.jawari2 else 4 if args.jawari4 else None
    jawari_values = (selected_jawari,) if selected_jawari else JAWARI_VALUES
    strict_overlay = selected_jawari is not None
    thread_pos = 1 if args.thread_pos05 else 0
    temperament = TUNING_JUST7 if args.thread_pos05 else 0
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        grid = list(pool.map(measure, all_note_cases(
            jawari_values, thread_pos, args.thread_pos05, temperament)))
        results = list(pool.map(measure, cases(
            jawari_values, thread_pos, args.thread_pos05, temperament)))
        if args.thread_pos05:
            for name, cross_temperament in (("equal", 0), ("Just Pythagorean", 2)):
                cross_grid = list(pool.map(measure, all_note_cases(
                    jawari_values, thread_pos, True, cross_temperament)))
                report(cross_grid, f"cross-check (informational): 7-limit Just nodes in {name} tuning")
    title = ("thread position +0.5 mm 7-limit Just calibration grid (gate)"
             if args.thread_pos05 else "calibration grid (gate)")
    report(grid, title, strict_overlay, args.thread_pos05)
    breakdown(grid, lambda case: case[1], "Sa")
    breakdown(grid, lambda case: case[3] if case[0] == "first" else None, "swara")
    report(results, "off-grid random cases (declared limits, not gated)", strict_overlay, args.thread_pos05)
    return int(any(exceeds(item, strict_overlay, args.thread_pos05) for item in grid))


if __name__ == "__main__":
    raise SystemExit(main())
