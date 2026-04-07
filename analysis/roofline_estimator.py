#!/usr/bin/env python3
"""Simple roofline estimate for 5-point stencil arithmetic intensity."""

from __future__ import annotations

import argparse


def main() -> int:
    parser = argparse.ArgumentParser(description="Estimate roofline bounds for heat stencil.")
    parser.add_argument("--peak-gflops", type=float, required=True, help="Peak FP64 GFLOP/s")
    parser.add_argument("--bandwidth-gbs", type=float, required=True, help="Sustained memory bandwidth GB/s")
    args = parser.parse_args()

    # Approximate per lattice update:
    # loads: center + 4 neighbors (5 doubles), store: 1 double => 48 bytes
    # flops: ~7 (4 adds + 2 mult + 1 add) for explicit update form
    bytes_per_lup = 48.0
    flops_per_lup = 7.0
    intensity = flops_per_lup / bytes_per_lup

    memory_bound_gflops = args.bandwidth_gbs * intensity
    attainable_gflops = min(args.peak_gflops, memory_bound_gflops)

    print(f"Arithmetic intensity (FLOP/byte): {intensity:.6f}")
    print(f"Memory-bound ceiling (GFLOP/s):   {memory_bound_gflops:.3f}")
    print(f"Compute peak (GFLOP/s):           {args.peak_gflops:.3f}")
    print(f"Attainable ceiling (GFLOP/s):     {attainable_gflops:.3f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
