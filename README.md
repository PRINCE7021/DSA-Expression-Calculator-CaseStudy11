# Case Study No. 11: Expression Calculator (Stacks & Expression Parsing)

**Student Name:** Prince Singh  
**Roll Number:** 150096725168  
**Program:** B.Tech CSE (2025–2029)  
**Subject:** Data Structures and Algorithm II (Semester III : Sprint II)  
**Institution:** ITM Skills University — School of Future Tech, Kharghar, Navi Mumbai  
**GitHub Repository:** [https://github.com/PRINCE7021/DSA-Expression-Calculator-CaseStudy11](https://github.com/PRINCE7021/DSA-Expression-Calculator-CaseStudy11)

---

## Project Overview

This repository presents an algorithmic investigation and empirical comparison of two canonical stack-based arithmetic expression evaluators implemented in strict **C++11** (without relying on `eval` or external parsing libraries):

1. **Approach 1 — Shunting Yard Infix-to-Postfix + Postfix Stack Evaluation** (`src/infix_postfix.cpp`): Converts an infix token stream into Reverse Polish Notation (RPN) using an operator stack, then evaluates the resulting postfix vector using an operand stack.
2. **Approach 2 — Dijkstra's Two-Stack Direct Evaluator** (`src/two_stack_direct.cpp`): Evaluates infix expressions in a single online pass using synchronized `values` (`double`) and `operators` (`char`) stacks via eager reductions.

Both evaluators share a deterministic lexical analyzer, explicit operator precedence (`*`, `/` > `+`, `-`), left-to-right associativity, floating-point division semantics, and strict error reporting (`src/evaluator.hpp`).

---

## Repository Structure

```text
DSA-Expression-Calculator-CaseStudy11/
├── src/
│   ├── evaluator.hpp            # Tokenizer, precedence/associativity rules, exceptions, metrics
│   ├── infix_postfix.cpp        # Approach 1: Shunting Yard + Postfix evaluator
│   ├── two_stack_direct.cpp     # Approach 2: Dijkstra's Two-Stack direct evaluator
│   └── main_benchmark.cpp       # 25-case validation suite + 50-run scalability benchmarks
├── scripts/
│   ├── generate_plots.py        # High-DPI monochrome runtime & memory comparison plots
│   └── build_deliverables.py    # Builds 5-page monochrome PDF report & 4-slide PPTX
├── data/
│   ├── test_results.csv         # Complete validation suite outputs (25/25 PASS)
│   └── benchmark_metrics.csv    # Benchmark averages & stddevs (N = 100 to 50,000 tokens)
├── visuals/
│   ├── runtime_comparison.png   # Monochrome runtime scalability plot (300 DPI)
│   └── memory_comparison.png    # Monochrome peak auxiliary memory plot (300 DPI)
├── docs/
│   ├── Algorithm_Design_Document.md
│   ├── Analytical_Report_Prince_Singh_150096725168.pdf
│   └── Presentation_Prince_Singh_150096725168.pptx
└── README.md
```

---

## Build & Execution Instructions

### 1. Compile and Run C++11 Validation & Benchmark Suite
```bash
mkdir -p build
g++ -std=c++11 -O2 -Wall -Wextra -pedantic \
    src/infix_postfix.cpp src/two_stack_direct.cpp src/main_benchmark.cpp \
    -o build/calc_bench

# Run full 25-case validation suite and scalability benchmarks (exports CSVs to data/)
./build/calc_bench

# Optional: evaluate any custom expression directly via CLI
./build/calc_bench --eval "((12.5 + 7.5) * 3 - 10) / 5"
```

### 2. Regenerate Monochrome Plots & Deliverables
```bash
python3 scripts/generate_plots.py
python3 scripts/build_deliverables.py
```

---

## Validation Results Summary (`data/test_results.csv`)

All **25 validation test cases** passed (`25/25 PASS`) with 100% output and exception agreement between Approach 1 and Approach 2:

| Category | Sample Expression | Expected Outcome | Status |
| :--- | :--- | :--- | :---: |
| Basic & Precedence | `2 + 3 * 4 - 6 / 2` | `11` | PASS |
| Left Associativity | `20 - 5 - 3`, `48 / 6 / 2` | `12`, `4` | PASS |
| Nested Parentheses | `((((10 + 2) * 3) - 6) / (2 + 3))` | `6` | PASS |
| Floating-Point & Spaces | `125.5 + 24.5 * 2.0 - 10.25 / 0.5` | `154` | PASS |
| Single-Number Boundary | `42`, `((( 7.5 )))` | `42`, `7.5` | PASS |
| Division by Zero (Direct & Computed) | `10 / 0`, `10 / (5 - 2 - 3)`, `25 / (0.1 + 0.2 - 0.3)` | `Math Error: Division by zero` | PASS |
| Unbalanced & Empty Parentheses | `((2 + 3) * 4`, `2 + 3) * 4`, `5 + () * 2` | `Syntax Error` | PASS |
| Malformed Operators / Empty / Invalid | `5 + * 3`, `* 5 + 2`, `5 + 3 *`, `5 (2 + 3)`, `5 + a * 2` | `Syntax / Lexical Error` | PASS |

---

## Scalability Benchmark Results (`data/benchmark_metrics.csv`)

Measured across **50 iterations per input size** (`N = 100` to `50,000` tokens, random valid expressions with `+`, `-`, `*`, `/`, decimals, and up to depth-6 parentheses):

| Tokens (`N`) | PF Total (`us`) | TS Total (`us`) | PF Algo (`us`) | TS Algo (`us`) | PF Peak Aux (Elems) | TS Peak Aux (Elems) | PF Bytes | TS Bytes |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 100 | 5.71 | 5.63 | 2.47 | 2.51 | 86.5 | 15.3 | 2,628.5 | 59.7 |
| 500 | 21.94 | 22.00 | 10.45 | 10.45 | 405.0 | 22.1 | 12,769.6 | 84.2 |
| 1,000 | 44.49 | 43.80 | 22.37 | 22.29 | 798.0 | 24.2 | 25,311.2 | 92.6 |
| 5,000 | 147.85 | 147.38 | 75.13 | 74.87 | 3,958.9 | 28.3 | 126,409.9 | 110.2 |
| 10,000 | 195.82 | 194.53 | 99.97 | 98.86 | 7,914.1 | 28.8 | 252,972.5 | 112.2 |
| 50,000 | 870.82 | 867.51 | 448.29 | 444.28 | 39,500.1 | 30.8 | 1,263,701.4 | 121.1 |

### Runtime Scalability
![Runtime Comparison](visuals/runtime_comparison.png)

### Peak Auxiliary Memory Comparison
![Memory Comparison](visuals/memory_comparison.png)

### Key Conclusion
- Both algorithms execute in **$\Theta(n)$ linear time** (~867.5–870.8 us end-to-end at `N = 50,000` tokens).
- **Dijkstra's Two-Stack Direct Evaluator (Approach 2)** is recommended for single-pass expression evaluation because its eager reduction keeps peak auxiliary memory bounded by nesting depth (**30.8 elements / 121.1 B** vs. **39,500.1 elements / 1.26 MB** for Approach 1 at `N = 50,000` — a **1,283× element reduction**).

---

## Submission Deliverables

- **Algorithm Design Document:** [docs/Algorithm_Design_Document.md](docs/Algorithm_Design_Document.md)
- **Analytical PDF Report (5 Pages, Monochrome):** [docs/Analytical_Report_Prince_Singh_150096725168.pdf](docs/Analytical_Report_Prince_Singh_150096725168.pdf)
- **4-Slide Academic Presentation (PPTX):** [docs/Presentation_Prince_Singh_150096725168.pptx](docs/Presentation_Prince_Singh_150096725168.pptx)
- **Validation & Benchmark Telemetry:** [data/test_results.csv](data/test_results.csv) | [data/benchmark_metrics.csv](data/benchmark_metrics.csv)
