#!/usr/bin/env python3
"""Plot weak scaling efficiency from CSV."""

from __future__ import annotations

import csv
import sys
from pathlib import Path


def main() -> int:
    if len(sys.argv) != 3:
        print("Usage: plot_weak_scaling.py <input_csv> <output_png>")
        return 1

    in_csv = Path(sys.argv[1])
    out_png = Path(sys.argv[2])
    if not in_csv.exists():
        print(f"Input not found: {in_csv}")
        return 1

    rows = []
    with in_csv.open("r", encoding="utf-8", newline="") as f:
        rows = list(csv.DictReader(f))
    if not rows:
        print("No rows in CSV.")
        return 1

    rows = sorted(rows, key=lambda r: int(r["ranks"]))
    ranks = [int(r["ranks"]) for r in rows]
    times = [float(r["time_sec"]) for r in rows]
    t1 = times[0]
    efficiency = [t1 / t for t in times]

    try:
        import matplotlib.pyplot as plt
    except ImportError:
        print("matplotlib not installed.")
        return 1

    fig, ax = plt.subplots(figsize=(6, 4), dpi=120)
    ax.plot(ranks, efficiency, marker="o", label="Measured")
    ax.axhline(1.0, linestyle="--", label="Ideal")
    ax.set_title("Weak Scaling Efficiency")
    ax.set_xlabel("Ranks")
    ax.set_ylabel("Efficiency")
    ax.set_ylim(0.0, 1.1)
    ax.grid(True, linestyle=":")
    ax.legend()

    fig.tight_layout()
    out_png.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(out_png)
    print(f"Wrote {out_png}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
