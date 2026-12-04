#!/usr/bin/env python3
"""
Generate pure monochrome/grayscale high-DPI analytical charts from
data/benchmark_metrics.csv for Case Study No. 11: Expression Calculator.
"""

import csv
import os
import tempfile

# Ensure matplotlib has a writable config/cache directory inside sandbox.
os.environ.setdefault("MPLCONFIGDIR", os.path.join(tempfile.gettempdir(), "mpl_cache_cs11"))

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker


def load_metrics(csv_path):
    rows = []
    with open(csv_path, "r", newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for r in reader:
            rows.append({
                "n": int(r["target_tokens"]),
                "actual_n": float(r["avg_actual_tokens"]),
                "pf_tot": float(r["postfix_avg_total_us"]),
                "pf_tot_std": float(r["postfix_std_total_us"]),
                "ts_tot": float(r["twostack_avg_total_us"]),
                "ts_tot_std": float(r["twostack_std_total_us"]),
                "pf_alg": float(r["postfix_avg_algo_us"]),
                "ts_alg": float(r["twostack_avg_algo_us"]),
                "pf_elems": float(r["postfix_avg_aux_elems"]),
                "ts_elems": float(r["twostack_avg_aux_elems"]),
                "pf_bytes": float(r["postfix_avg_aux_bytes"]),
                "ts_bytes": float(r["twostack_avg_aux_bytes"]),
            })
    return rows


def setup_monochrome_style():
    plt.rcParams.update({
        "font.family": "sans-serif",
        "font.sans-serif": ["DejaVu Sans", "Helvetica", "Arial"],
        "font.size": 10,
        "axes.edgecolor": "#111111",
        "axes.linewidth": 1.0,
        "axes.facecolor": "#FFFFFF",
        "figure.facecolor": "#FFFFFF",
        "text.color": "#000000",
        "xtick.color": "#111111",
        "ytick.color": "#111111",
    })


def plot_runtime(rows, out_path):
    setup_monochrome_style()
    fig, ax = plt.subplots(figsize=(7.2, 4.5), dpi=300)

    ns = [r["n"] for r in rows]
    pf_tot = [r["pf_tot"] for r in rows]
    pf_tot_std = [r["pf_tot_std"] for r in rows]
    ts_tot = [r["ts_tot"] for r in rows]
    ts_tot_std = [r["ts_tot_std"] for r in rows]
    pf_alg = [r["pf_alg"] for r in rows]
    ts_alg = [r["ts_alg"] for r in rows]

    # End-to-end timing curves (with +/- 1 SD)
    ax.errorbar(
        ns, pf_tot, yerr=pf_tot_std,
        color="#000000", linestyle="-", linewidth=1.8,
        marker="o", markersize=6, markerfacecolor="#000000", markeredgecolor="#000000",
        capsize=3, elinewidth=0.9, label="Approach 1: Infix->Postfix (End-to-End)"
    )
    ax.errorbar(
        ns, ts_tot, yerr=ts_tot_std,
        color="#444444", linestyle="--", linewidth=1.8,
        marker="s", markersize=6, markerfacecolor="#FFFFFF", markeredgecolor="#222222",
        capsize=3, elinewidth=0.9, label="Approach 2: Two-Stack Direct (End-to-End)"
    )

    # Core evaluation timing curves (excluding shared tokenizer)
    ax.plot(
        ns, pf_alg,
        color="#555555", linestyle="-.", linewidth=1.5,
        marker="^", markersize=5.5, markerfacecolor="#555555", markeredgecolor="#222222",
        label="Approach 1: Core Algorithm Only"
    )
    ax.plot(
        ns, ts_alg,
        color="#888888", linestyle=":", linewidth=1.8,
        marker="D", markersize=5, markerfacecolor="#FFFFFF", markeredgecolor="#444444",
        label="Approach 2: Core Algorithm Only"
    )

    # Annotate key endpoints cleanly without overlapping trend lines
    ax.annotate(f"End-to-End: {pf_tot[-1]:.1f} vs {ts_tot[-1]:.1f} us",
                xy=(ns[-1], pf_tot[-1]),
                xytext=(-175, 16), textcoords="offset points",
                fontsize=8.5, fontweight="bold", color="#000000",
                bbox=dict(boxstyle="round,pad=0.2", fc="#FFFFFF", ec="#CCCCCC", lw=0.6))
    ax.annotate(f"Core Algo: {pf_alg[-1]:.1f} vs {ts_alg[-1]:.1f} us",
                xy=(ns[-1], ts_alg[-1]),
                xytext=(-165, -24), textcoords="offset points",
                fontsize=8.5, color="#222222",
                bbox=dict(boxstyle="round,pad=0.2", fc="#FFFFFF", ec="#CCCCCC", lw=0.6))

    ax.set_title("Runtime Scalability Comparison (50-Run Mean, O(n) Linear Growth)",
                 fontsize=11.5, fontweight="bold", pad=12, color="#000000")
    ax.set_xlabel("Expression Size (Input Tokens, N)", fontsize=10, fontweight="bold")
    ax.set_ylabel("Execution Time (microseconds, us)", fontsize=10, fontweight="bold")

    ax.xaxis.set_major_formatter(ticker.StrMethodFormatter("{x:,.0f}"))
    ax.yaxis.set_major_formatter(ticker.StrMethodFormatter("{x:,.0f}"))
    ax.set_xlim(-1500, 53500)
    ax.set_ylim(0, max(pf_tot) * 1.16)

    ax.grid(True, which="major", linestyle="-", linewidth=0.5, color="#D4D4D4")
    ax.spines["top"].set_visible(False)
    ax.spines["right"].set_visible(False)
    ax.legend(loc="upper left", frameon=True, facecolor="#FFFFFF", edgecolor="#999999", fontsize=8.5)

    plt.tight_layout()
    plt.savefig(out_path, dpi=300, facecolor="#FFFFFF")
    plt.close(fig)


def plot_memory(rows, out_path):
    setup_monochrome_style()
    fig, ax = plt.subplots(figsize=(7.2, 4.5), dpi=300)

    ns = [r["n"] for r in rows]
    pf_elems = [r["pf_elems"] for r in rows]
    ts_elems = [r["ts_elems"] for r in rows]

    ax.plot(
        ns, pf_elems,
        color="#000000", linestyle="-", linewidth=2.0,
        marker="o", markersize=6.5, markerfacecolor="#000000", markeredgecolor="#000000",
        label="Approach 1: Infix->Postfix (O(n) Postfix Buffer + Stack)"
    )
    ax.plot(
        ns, ts_elems,
        color="#555555", linestyle="--", linewidth=2.0,
        marker="s", markersize=6.5, markerfacecolor="#FFFFFF", markeredgecolor="#222222",
        label="Approach 2: Two-Stack Direct (O(depth) Active Stacks)"
    )

    ax.set_yscale("log")
    ax.set_xscale("log")

    # Annotate exact element counts on all data points for immediate visual clarity
    for i, (x, y1, y2) in enumerate(zip(ns, pf_elems, ts_elems)):
        lbl1 = f"{y1:,.0f}" if y1 >= 100 else f"{y1:.1f}"
        lbl2 = f"{y2:.1f}"
        dx = -8 if i == len(ns) - 1 else 0
        ax.annotate(lbl1, xy=(x, y1), xytext=(dx, 8), textcoords="offset points",
                    ha="center", fontsize=8, fontweight="bold", color="#000000")
        ax.annotate(lbl2, xy=(x, y2), xytext=(dx, -14), textcoords="offset points",
                    ha="center", fontsize=8, color="#333333")

    ax.set_title("Peak Auxiliary Memory Comparison (Log-Log Scale)",
                 fontsize=11.5, fontweight="bold", pad=12, color="#000000")
    ax.set_xlabel("Expression Size (Input Tokens, N — Log Scale)", fontsize=10, fontweight="bold")
    ax.set_ylabel("Peak Auxiliary Elements (Count — Log Scale)", fontsize=10, fontweight="bold")

    ax.set_xticks(ns)
    ax.get_xaxis().set_major_formatter(ticker.FuncFormatter(lambda x, _: f"{int(x):,}"))
    ax.xaxis.set_minor_formatter(ticker.NullFormatter())
    ax.set_ylim(5, 120000)
    ax.set_xlim(75, 70000)

    ax.grid(True, which="major", linestyle="-", linewidth=0.5, color="#CCCCCC")
    ax.grid(True, which="minor", linestyle=":", linewidth=0.4, color="#E6E6E6")
    ax.spines["top"].set_visible(False)
    ax.spines["right"].set_visible(False)
    ax.legend(loc="upper left", frameon=True, facecolor="#FFFFFF", edgecolor="#999999", fontsize=8.5)

    plt.tight_layout()
    plt.savefig(out_path, dpi=300, facecolor="#FFFFFF")
    plt.close(fig)


def main():
    base_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    csv_path = os.path.join(base_dir, "data", "benchmark_metrics.csv")
    runtime_out = os.path.join(base_dir, "visuals", "runtime_comparison.png")
    memory_out = os.path.join(base_dir, "visuals", "memory_comparison.png")

    os.makedirs(os.path.dirname(runtime_out), exist_ok=True)
    rows = load_metrics(csv_path)
    plot_runtime(rows, runtime_out)
    plot_memory(rows, memory_out)
    print(f"Generated {runtime_out}")
    print(f"Generated {memory_out}")


if __name__ == "__main__":
    main()
