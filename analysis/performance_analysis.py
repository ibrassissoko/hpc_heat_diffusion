#!/usr/bin/env python3
"""Aggregate solver CSV outputs and print summary tables."""

from __future__ import annotations

import csv
import statistics
import sys
from collections import defaultdict
from pathlib import Path


def load_rows(path: Path) -> list[dict[str, str]]:
    with path.open("r", encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


def summarize(rows: list[dict[str, str]]) -> None:
    groups: dict[tuple[str, int, int], list[float]] = defaultdict(list)
    for r in rows:
        key = (r["mode"], int(r["ranks"]), int(r["threads"]))
        groups[key].append(float(r["time_sec"]))

    print("mode,ranks,threads,nruns,mean_time_sec,stddev_time_sec")
    for key in sorted(groups):
        values = groups[key]
        mean = statistics.fmean(values)
        stddev = statistics.pstdev(values) if len(values) > 1 else 0.0
        print(f"{key[0]},{key[1]},{key[2]},{len(values)},{mean:.6f},{stddev:.6f}")


def main() -> int:
    if len(sys.argv) != 2:
        print("Usage: performance_analysis.py <csv_file>")
        return 1
    path = Path(sys.argv[1])
    if not path.exists():
        print(f"Input CSV not found: {path}")
        return 1
    rows = load_rows(path)
    if not rows:
        print("No data rows.")
        return 1
    summarize(rows)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
