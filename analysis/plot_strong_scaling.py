#!/usr/bin/env python3
"""Plot strong scaling speedup/efficiency from CSV."""

from __future__ import annotations

import csv
import sys
from pathlib import Path


def main() -> int:
    if len(sys.argv) != 3:
        print("Usage: plot_strong_scaling.py <input_csv> <output_png>")
        return 1

    in_csv = Path(sys.argv[1])
    out_png = Path(sys.argv[2])
    if not in_csv.exists():
        print(f"Input not found: {in_csv}")
        return 1

    rows = []
    with in_csv.open("r", encoding="utf-8", newline="") as f:
        for row in csv.DictReader(f):
            rows.append(row)
    if not rows:
        print("No rows in CSV.")
        return 1

    rows = sorted(rows, key=lambda r: int(r["ranks"]))
    ranks = [int(r["ranks"]) for r in rows]
    times = [float(r["time_sec"]) for r in rows]

    base = times[0]
    speedup = [base / t for t in times]
    efficiency = [s / p for s, p in zip(speedup, ranks)]

    try:
        import matplotlib.pyplot as plt
    except ImportError:
        print("matplotlib not installed.")
        return 1

    fig, ax = plt.subplots(1, 2, figsize=(11, 4), dpi=120)

    ax[0].plot(ranks, speedup, marker="o", label="Measured")
    ax[0].plot(ranks, ranks, linestyle="--", label="Ideal")
    ax[0].set_title("Strong Scaling Speedup")
    ax[0].set_xlabel("Ranks")
    ax[0].set_ylabel("Speedup")
    ax[0].grid(True, linestyle=":")
    ax[0].legend()

    ax[1].plot(ranks, efficiency, marker="o", label="Efficiency")
    ax[1].axhline(1.0, linestyle="--", label="Ideal")
    ax[1].set_title("Strong Scaling Efficiency")
    ax[1].set_xlabel("Ranks")
    ax[1].set_ylabel("Efficiency")
    ax[1].set_ylim(0.0, 1.05)
    ax[1].grid(True, linestyle=":")
    ax[1].legend()

    fig.tight_layout()
    out_png.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(out_png)
    print(f"Wrote {out_png}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
