#!/usr/bin/env python3
"""Check tanpura pitches for all six calibrated jawari values (1..6).

Random cases with Sa between grid points are off-grid: their worst errors are reported as declared limits
(DECISIONS.md) and do not fail the run.

Run after building the probe: python3 tools/reference/verify_pitch.py --jobs 4
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import itertools
import random

from calibrate_pitch import render_pitch

LIMIT_CENTS = 0.1
PREVIEW_LIMIT_CENTS = 0.5  # FX plucks: the centroid still sees their transients, see DECISIONS.md
JAWARI_VALUES = (1, 2, 3, 4, 5, 6)


def limit(kind, strict_overlay=False):
    strict = strict_overlay
    return PREVIEW_LIMIT_CENTS if kind == "preview" else 0.01 if strict else LIMIT_CENTS


def exceeds(item, strict_overlay=False):
    return (item[0] if strict_overlay else round(item[0], 2)) > limit(item[2][0], strict_overlay)


def cases(jawari_values=JAWARI_VALUES):
    rng = random.Random(20261120)
    kinds = (("first", 500), ("sa", 200), ("kharaj", 200), ("preview", 200))
    for kind, count in kinds:
        for _ in range(count):
            sa, jawari = rng.randint(-1900, 700), rng.choice(jawari_values)
            selection = rng.randrange(18) if kind == "first" else rng.randrange(-31, 8) * 100 if kind == "preview" else 0
            fine = 0 if kind == "preview" else rng.randint(-50, 50)
            a4 = rng.choice((4150, 4320, 4400, 4460, 4660, rng.randint(4150, 4660)))
            yield kind, sa, jawari, selection, fine, a4

    sas = (-1900, -1800, -1200, -500, 0, 350, 500, 600, 700)
    tuning = ((-50, 4150), (-50, 4400), (-43, 4460), (0, 4400), (50, 4400), (50, 4660))
    for sa, jawari, swara, (fine, a4) in itertools.product(
            sas, jawari_values, (0, 10, 11, 12, 16, 17), tuning):
        yield "first", sa, jawari, swara, fine, a4


def measure(case):
    kind, sa, jawari, selection, fine, a4 = case
    _, error = render_pitch(sa, jawari, kind, selection, fine=fine, a4=a4)
    return abs(error), error, case


def all_note_cases(jawari_values=JAWARI_VALUES):
    for sa, jawari in itertools.product(range(-1900, 701, 100), jawari_values):
        for swara in range(18):
            yield "first", sa, jawari, swara, 0, 4400
        yield "sa", sa, jawari, 0, 0, 4400
        yield "kharaj", sa, jawari, 0, 0, 4400
    for sa, jawari, note in itertools.product(range(-1900, 701, 100), jawari_values,
                                               range(-3100, 701, 100)):
        yield "preview", sa, jawari, note, 0, 4400


def report(results, title, strict_overlay=False):
    print(title)
    for kind in ("first", "sa", "kharaj", "preview"):
        group = [item for item in results if item[2][0] == kind]
        if group:
            print(f"{kind:8s} {len(group):4d} cases; max {max(item[0] for item in group):.3f} cents; "
                  f"{sum(exceeds(item, strict_overlay) for item in group)} above "
                  f"{limit(kind, strict_overlay)} cents")
    outliers = sorted((item for item in results if exceeds(item, strict_overlay)), reverse=True)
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
    parser.add_argument("--jawari-values", metavar="N", type=int, nargs="+", choices=range(1, 7),
                        help="verify only these base-table jawari columns")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    if args.jawari_values and (args.jawari2 or args.jawari4):
        parser.error("--jawari-values cannot be combined with an overlay")
    if args.jawari_values and len(set(args.jawari_values)) != len(args.jawari_values):
        parser.error("--jawari-values must not contain duplicates")
    selected_jawari = 2 if args.jawari2 else 4 if args.jawari4 else None
    jawari_values = (tuple(sorted(args.jawari_values)) if args.jawari_values else
                     (selected_jawari,) if selected_jawari else JAWARI_VALUES)
    strict_overlay = selected_jawari is not None
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        grid = list(pool.map(measure, all_note_cases(jawari_values)))
        results = list(pool.map(measure, cases(jawari_values)))
    report(grid, "calibration grid (gate)", strict_overlay)
    breakdown(grid, lambda case: case[1], "Sa")
    breakdown(grid, lambda case: case[3] if case[0] == "first" else None, "swara")
    report(results, "off-grid random cases (declared limits, not gated)", strict_overlay)
    return int(any(exceeds(item, strict_overlay) for item in grid))


if __name__ == "__main__":
    raise SystemExit(main())
