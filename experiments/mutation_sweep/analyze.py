#!/usr/bin/env python3
"""Analyze the Phase 3.4 mutation-rate sweep CSVs.

Each CSV is one headless run: --ticks 18000 (300 sim-seconds), seeds 1-10,
mutation rates {0.0, 0.05, 0.1, 0.25, 0.5, 1.0}.
"""
import csv
import glob
import os
import statistics
import sys

# Column indices from DataLogger::header()
COL = {
    "time": 0, "organisms": 1, "cells": 4, "births": 6, "deaths": 7,
    "stddev_consumer": 13, "stddev_motor": 15, "stddev_producer": 17,
    "stddev_sensor": 19, "stddev_storage": 21, "stddev_radius": 23,
    "stddev_sense_range": 25, "stddev_metabolism": 27,
    "genome_diversity": 32,
}
STDDEV_COLS = ["stddev_consumer", "stddev_motor", "stddev_producer",
               "stddev_sensor", "stddev_storage", "stddev_radius",
               "stddev_sense_range", "stddev_metabolism"]


def analyze(path):
    rows = []
    with open(path, newline="") as f:
        for row in csv.reader(f):
            if not row or row[0] == "time":
                continue
            try:
                rows.append([float(v) for v in row])
            except ValueError:
                continue
    if not rows:
        return None

    extinct_at = None
    for r in rows:
        if r[COL["organisms"]] == 0:
            extinct_at = r[COL["time"]]
            break

    last = rows[-1]
    mean_stddev = 0.0
    n_std = 0
    for r in rows:
        s = sum(r[COL[c]] for c in STDDEV_COLS) / len(STDDEV_COLS)
        mean_stddev += s
        n_std += 1
    mean_stddev /= max(1, n_std)

    mean_diversity = statistics.mean(r[COL["genome_diversity"]] for r in rows)

    return {
        "file": os.path.basename(path),
        "extinct": extinct_at is not None,
        "extinct_time": extinct_at,
        "final_organisms": last[COL["organisms"]],
        "final_cells": last[COL["cells"]],
        "births": last[COL["births"]],
        "deaths": last[COL["deaths"]],
        "mean_trait_stddev": mean_stddev,
        "final_diversity": last[COL["genome_diversity"]],
        "mean_diversity": mean_diversity,
    }


def main():
    pattern = sys.argv[1] if len(sys.argv) > 1 else "experiments/mutation_sweep/mr*_s*.csv"
    results = {}
    for path in sorted(glob.glob(pattern)):
        base = os.path.basename(path)
        # mr{rate}_s{seed}.csv -> rate
        rate = base.split("_")[0][2:]
        r = analyze(path)
        if r:
            results.setdefault(rate, []).append(r)

    print(f"{'rate':>6} {'n':>3} {'extinct':>8} {'mean_ext_t':>10} "
          f"{'final_pop':>10} {'births':>7} {'trait_sd':>9} {'diversity':>9}")
    for rate in sorted(results, key=float):
        runs = results[rate]
        n = len(runs)
        extinct = [r for r in runs if r["extinct"]]
        ext_times = [r["extinct_time"] for r in extinct]
        mean_ext = statistics.mean(ext_times) if ext_times else float("nan")
        mean_pop = statistics.mean(r["final_organisms"] for r in runs)
        mean_births = statistics.mean(r["births"] for r in runs)
        mean_sd = statistics.mean(r["mean_trait_stddev"] for r in runs)
        mean_div = statistics.mean(r["mean_diversity"] for r in runs)
        print(f"{rate:>6} {n:>3} {len(extinct):>8} "
              f"{mean_ext:>10.1f} {mean_pop:>10.1f} {mean_births:>7.1f} "
              f"{mean_sd:>9.2f} {mean_div:>9.3f}")

    # Per-run detail for extinct runs
    print("\nExtinct runs:")
    for rate in sorted(results, key=float):
        for r in results[rate]:
            if r["extinct"]:
                print(f"  mr={rate} {r['file']}: extinct at t={r['extinct_time']:.0f}s "
                      f"births={r['births']:.0f}")


if __name__ == "__main__":
    main()
