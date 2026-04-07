#!/usr/bin/env python3
from __future__ import annotations

import csv
import math
from pathlib import Path
from typing import Dict, List

ROOT = Path(__file__).resolve().parents[2]
RESULTS = ROOT / "results"
PRESENTATION = ROOT / "presentation"
TABLES = PRESENTATION / "tables"
DATA = PRESENTATION / "data"
FIGURES = PRESENTATION / "figures"


def read_csv(path: Path) -> List[Dict[str, str]]:
    with path.open("r", encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


def write_csv(path: Path, rows: List[Dict[str, object]], header: List[str]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=header)
        w.writeheader()
        for r in rows:
            w.writerow(r)


def write_text(path: Path, content: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8")


def row(*cells: str) -> str:
    return " & ".join(cells) + " " + "\\\\"


def f3(x: float) -> str:
    return f"{x:.3f}"


def f6(x: float) -> str:
    return f"{x:.6f}"


def compute_field_diff_metrics(field_seq: Path, field_omp: Path) -> Dict[str, float]:
    max_abs = 0.0
    l2_acc = 0.0
    l2_ref = 0.0

    with field_seq.open("r", encoding="utf-8") as fs, field_omp.open("r", encoding="utf-8") as fo:
        next(fs)
        next(fo)
        for ls, lo in zip(fs, fo):
            ts = float(ls.rsplit(",", 1)[1])
            to = float(lo.rsplit(",", 1)[1])
            d = abs(ts - to)
            max_abs = max(max_abs, d)
            l2_acc += d * d
            l2_ref += ts * ts

    l2_abs = math.sqrt(l2_acc)
    l2_rel = 0.0 if l2_ref == 0.0 else l2_abs / math.sqrt(l2_ref)
    return {"max_abs": max_abs, "l2_abs": l2_abs, "l2_rel": l2_rel}


def build_assets() -> None:
    TABLES.mkdir(parents=True, exist_ok=True)
    DATA.mkdir(parents=True, exist_ok=True)
    FIGURES.mkdir(parents=True, exist_ok=True)

    perf_rows = read_csv(RESULTS / "perf_campaign.csv")
    sens_rows = read_csv(RESULTS / "sensitivity_campaign.csv")
    cons_rows = read_csv(RESULTS / "consistency_perf.csv")

    # main perf table + derived data
    seq = next(r for r in perf_rows if r["mode"] == "seq")
    t_seq = float(seq["time_sec"])

    lines = [
        r"\begin{tabular}{lrrrrr}",
        r"\toprule",
        row("Mode", "Threads", "$t_{compute}$ (s)", "MLUPS", "Speedup vs seq", "Efficacite"),
        r"\midrule",
    ]

    perf_plot = []
    ordered = sorted(perf_rows, key=lambda r: (0 if r["mode"] == "seq" else 1, int(r["threads"])))
    for r in ordered:
        mode = r["mode"]
        th = int(r["threads"])
        t = float(r["time_sec"])
        ml = float(r["mlups"])
        sp = t_seq / t
        eff = sp / (1 if mode == "seq" else th)
        label = "seq" if mode == "seq" else "omp"
        lines.append(row(label, str(th), f6(t), f3(ml), f3(sp), f3(eff)))
        perf_plot.append({
            "mode": label,
            "threads": th,
            "time_sec": f"{t:.10f}",
            "mlups": f"{ml:.10f}",
            "speedup": f"{sp:.10f}",
            "efficiency": f"{eff:.10f}",
        })

    lines += [r"\bottomrule", r"\end{tabular}"]
    write_text(TABLES / "table_main_perf.tex", "\n".join(lines) + "\n")
    write_csv(
        DATA / "perf_plot.csv",
        perf_plot,
        ["mode", "threads", "time_sec", "mlups", "speedup", "efficiency"],
    )
    write_csv(
        DATA / "perf_omp_plot.csv",
        [r for r in perf_plot if r["mode"] == "omp"],
        ["mode", "threads", "time_sec", "mlups", "speedup", "efficiency"],
    )

    # sensitivity table + derived data (mapping by execution order)
    sens_labels = [
        "seq_gaussian_dirichlet",
        "seq_gaussian_neumann",
        "seq_random_dirichlet",
        "omp4_gaussian_dirichlet",
        "omp4_gaussian_neumann",
        "omp4_random_dirichlet",
    ]
    lines2 = [
        r"\begin{tabular}{lrr}",
        r"\toprule",
        row("Scenario", "$t_{compute}$ (s)", "MLUPS"),
        r"\midrule",
    ]
    sens_plot = []
    for label, r in zip(sens_labels, sens_rows[:6]):
        t = float(r["time_sec"])
        ml = float(r["mlups"])
        lines2.append(row(label.replace("_", "+", 1).replace("_", "+", 1).replace("_", "+", 1), f6(t), f3(ml)))
        sens_plot.append({"scenario": label, "time_sec": f"{t:.10f}", "mlups": f"{ml:.10f}"})
    lines2 += [r"\bottomrule", r"\end{tabular}"]
    write_text(TABLES / "table_sensitivity.tex", "\n".join(lines2) + "\n")
    write_csv(DATA / "sensitivity_plot.csv", sens_plot, ["scenario", "time_sec", "mlups"])

    # validation norms + consistency perf
    metrics = compute_field_diff_metrics(RESULTS / "field_seq.csv", RESULTS / "field_omp.csv")
    lines3 = [
        r"\begin{tabular}{lr}",
        r"\toprule",
        row("Metrique de coherence seq/omp", "Valeur"),
        r"\midrule",
        row("MAX\\_ABS\\_DIFF", f"{metrics['max_abs']:.16e}"),
        row("L2\\_ABS", f"{metrics['l2_abs']:.16e}"),
        row("L2\\_REL", f"{metrics['l2_rel']:.16e}"),
        r"\bottomrule",
        r"\end{tabular}",
    ]
    write_text(TABLES / "table_validation_norms.tex", "\n".join(lines3) + "\n")

    t0 = float(cons_rows[0]["time_sec"])
    lines4 = [
        r"\begin{tabular}{lrrrr}",
        r"\toprule",
        row("Mode", "Threads", "$t_{compute}$ (s)", "MLUPS", "Speedup local"),
        r"\midrule",
    ]
    cons_plot = []
    for r in cons_rows:
        t = float(r["time_sec"])
        ml = float(r["mlups"])
        sp = t0 / t if t > 0 else 0.0
        lines4.append(row(r["mode"], r["threads"], f6(t), f3(ml), f3(sp)))
        cons_plot.append({
            "mode": r["mode"],
            "threads": r["threads"],
            "time_sec": f"{t:.10f}",
            "mlups": f"{ml:.10f}",
            "speedup": f"{sp:.10f}",
        })
    lines4 += [r"\bottomrule", r"\end{tabular}"]
    write_text(TABLES / "table_consistency_perf.tex", "\n".join(lines4) + "\n")
    write_csv(DATA / "consistency_plot.csv", cons_plot, ["mode", "threads", "time_sec", "mlups", "speedup"])

    omp8 = next(r for r in perf_rows if r["mode"] == "omp" and int(r["threads"]) == 8)
    t_omp8 = float(omp8["time_sec"])
    sp8 = t_seq / t_omp8
    eff8 = sp8 / 8.0
    bw_est = float(omp8["mlups"]) * 1e6 * 48.0 / 1e9

    summary = (
        "MAIN_CASE=2048x2048x600\n"
        f"T_SEQ={t_seq:.7f}\n"
        f"T_OMP8={t_omp8:.7f}\n"
        f"SPEEDUP_OMP8={sp8:.6f}\n"
        f"EFF_OMP8={eff8:.6f}\n"
        f"MLUPS_OMP8={float(omp8['mlups']):.6f}\n"
        f"BW_EST_GBPS={bw_est:.6f}\n"
    )
    write_text(TABLES / "metrics_summary.txt", summary)

    # copy raw csv for overleaf portability
    for name in ["perf_campaign.csv", "sensitivity_campaign.csv", "consistency_perf.csv"]:
        src = RESULTS / name
        dst = DATA / name
        dst.write_text(src.read_text(encoding="utf-8"), encoding="utf-8")


if __name__ == "__main__":
    build_assets()
    print("Presentation assets generated in presentation/data and presentation/tables")
