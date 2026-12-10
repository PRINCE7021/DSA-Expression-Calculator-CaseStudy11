# Expression Calculator — Stacks & Expression Parsing (Case Study No. 11)

![Language: C++11](https://img.shields.io/badge/Language-C%2B%2B11-black?style=flat-square)
![Topic: Stacks & Expression Parsing](https://img.shields.io/badge/Topic-Stacks%20%26%20Expression%20Parsing-333333?style=flat-square)
![Benchmarking: std::chrono](https://img.shields.io/badge/Benchmarking-std%3A%3Achrono-555555?style=flat-square)
![Status: Complete](https://img.shields.io/badge/Status-Complete-111111?style=flat-square)

| Field | Details |
| :--- | :--- |
| **Author** | **Prince Singh** ([@PRINCE7021](https://github.com/PRINCE7021)) |
| **Roll Number** | `150096725168` |
| **Course** | Data Structures and Algorithm II (Semester III : Sprint II) — Case Study No. 11 |
| **Program & Institution** | B.Tech CSE (2025–2029), School of Future Tech, ITM Skills University, Kharghar, Navi Mumbai |
| **Repository** | [https://github.com/PRINCE7021/DSA-Expression-Calculator-CaseStudy11](https://github.com/PRINCE7021/DSA-Expression-Calculator-CaseStudy11) |

---

## 1. Project Overview & Problem Statement

This project implements, validates, and empirically benchmarks an arithmetic **Expression Calculator** written from scratch in **C++11**—without using any built-in `eval()` engine, scripting runtime, or external parser generator.

Given an arbitrary infix arithmetic string containing multi-digit integers, IEEE 754 floating-point numbers, the four binary operators (`+`, `-`, `*`, `/`), deeply nested parentheses `((...))`, and irregular whitespace, the evaluator computes the exact numeric result or throws a structured diagnostic error.

> **Submission Focus:** Per the Case Study No. 11 specification, this project emphasizes **algorithmic investigation, correctness invariants, edge-case validation, and high-resolution empirical benchmarking** rather than a GUI or standalone consumer application.

### Table of Contents
1. [Project Overview & Problem Statement](#1-project-overview--problem-statement)
2. [Beginner-Friendly Guide: Core DSA Concepts Explained](#2-beginner-friendly-guide-core-dsa-concepts-explained)
3. [How It Works: Step-by-Step Walkthrough of Both Algorithms](#3-how-it-works-step-by-step-walkthrough-of-both-algorithms)
4. [System Architecture & Repository Structure](#4-system-architecture--repository-structure)
5. [Edge Cases & Defensive Error Handling](#5-edge-cases--defensive-error-handling)
6. [Experimental Validation & Performance Benchmarks](#6-experimental-validation--performance-benchmarks)
7. [Quick Start: How to Build & Run Locally](#7-quick-start-how-to-build--run-locally)
8. [Project Deliverables & Documentation Links](#8-project-deliverables--documentation-links)

---

## 2. Beginner-Friendly Guide: Core DSA Concepts Explained

If you are encountering expression parsing for the first time, three foundational Data Structures & Algorithms (DSA) ideas power everything in this repository:

### 2.1 The Stack Data Structure (LIFO)
A **Stack** is a linear Abstract Data Type (ADT) governed by the **Last-In, First-Out (LIFO)** rule—the most recently inserted element is always the first one removed, much like a vertical stack of plates.

```text
    push(4)          top() -> 4          pop() -> 4
      |                 |                   |
      v                 v                   ^
   +-----+           +-----+             +-----+
   |  4  |           |  4  |             |  3  |  (new top)
   +-----+           +-----+             +-----+
   |  3  |           |  3  |             |  1  |
   +-----+           +-----+             +-----+
   |  1  |           |  1  |
   +-----+           +-----+
```

Every operation runs in **$O(1)$ constant time**:
- `push(x)`: Places `x` on top of the stack.
- `pop()`: Removes the top element.
- `top()`: Inspects the top element without removing it.
- `empty()`: Returns `true` when zero elements remain (essential before calling `top()` or `pop()`).

### 2.2 Expression Notations: Infix vs. Postfix (Reverse Polish Notation)
- **Infix Notation** (`3 + 4 * 2`): Operators sit *between* operands. Humans read infix naturally, but a computer scanning left-to-right cannot immediately compute `3 + 4` because `*` further right has higher precedence—and parentheses can wrap arbitrary subexpressions.
- **Postfix / RPN Notation** (`3 4 2 * +`): Operators sit immediately *after* their operands. Postfix has **zero parentheses** and **zero precedence ambiguity**—a single left-to-right scan with one value stack evaluates it directly (`4 * 2 = 8`, then `3 + 8 = 11`).

### 2.3 Operator Precedence & Associativity
To make evaluation deterministic, grammar rules must resolve two questions before any code runs:
1. **Precedence (Who binds tighter?):** `*` and `/` have **Precedence 2**; `+` and `-` have **Precedence 1**. Thus `2 + 3 * 4 = 2 + 12 = 14`.
2. **Associativity (Tie-breaking at equal precedence):** All four operators are **left-associative**. Ties evaluate left-to-right, ensuring `20 - 5 - 3 = (20 - 5) - 3 = 12` and `48 / 6 / 2 = (48 / 6) / 2 = 4`.
3. **Parentheses Override:** An opening `(` temporarily suspends pending outer operators until its matching `)` completes the inner subexpression.

---

## 3. How It Works: Step-by-Step Walkthrough of Both Algorithms

Let us trace the exact same expression **`(3 + 4) * 2`** through both algorithms implemented in this project.

### 3.1 Approach 1: Shunting Yard (Infix-to-Postfix) + Postfix Evaluator
Implemented in [`src/infix_postfix.cpp`](src/infix_postfix.cpp), Approach 1 splits execution into **two sequential passes**:

**Pass 1 — Infix to Postfix Conversion (Shunting Yard):**

| Step | Input Token | Action Taken | `opStack` (bottom → top) | `postfix` Output Queue |
| :---: | :---: | :--- | :--- | :--- |
| 1 | `(` | Push `(` onto `opStack` as precedence barrier | `[ ( ]` | `[]` |
| 2 | `3` | Emit number directly to `postfix` | `[ ( ]` | `[ 3 ]` |
| 3 | `+` | Top is `(`, so push `+` onto `opStack` | `[ (, + ]` | `[ 3 ]` |
| 4 | `4` | Emit number directly to `postfix` | `[ (, + ]` | `[ 3, 4 ]` |
| 5 | `)` | Pop operators to `postfix` until `(`, then discard `(` | `[]` | `[ 3, 4, + ]` |
| 6 | `*` | `opStack` is empty; push `*` | `[ * ]` | `[ 3, 4, + ]` |
| 7 | `2` | Emit number directly to `postfix` | `[ * ]` | `[ 3, 4, +, 2 ]` |
| 8 | `EOF` | Drain remaining `opStack` to `postfix` | `[]` | **`[ 3, 4, +, 2, * ]`** |

**Pass 2 — Postfix Stack Evaluation:**

| Step | Postfix Token | Action Taken | `evalStack` (bottom → top) |
| :---: | :---: | :--- | :--- |
| 1 | `3` | Push `3` | `[ 3 ]` |
| 2 | `4` | Push `4` | `[ 3, 4 ]` |
| 3 | `+` | Pop `rhs=4`, `lhs=3`; push `3 + 4 = 7` | `[ 7 ]` |
| 4 | `2` | Push `2` | `[ 7, 2 ]` |
| 5 | `*` | Pop `rhs=2`, `lhs=7`; push `7 * 2 = 14` | **`[ 14 ]`** |

### 3.2 Approach 2: Dijkstra's Two-Stack Direct Evaluator
Implemented in [`src/two_stack_direct.cpp`](src/two_stack_direct.cpp), Approach 2 eliminates the intermediate `postfix` buffer entirely by reducing subexpressions eagerly in **one single pass** using synchronized `values` and `operators` stacks:

| Step | Input Token | Action Taken | `values` Stack | `operators` Stack |
| :---: | :---: | :--- | :--- | :--- |
| 1 | `(` | Push `(` onto `operators` | `[]` | `[ ( ]` |
| 2 | `3` | Push `3` onto `values` | `[ 3 ]` | `[ ( ]` |
| 3 | `+` | Top is `(`, push `+` onto `operators` | `[ 3 ]` | `[ (, + ]` |
| 4 | `4` | Push `4` onto `values` | `[ 3, 4 ]` | `[ (, + ]` |
| 5 | `)` | Reduce until `(`: pop `+`, `4`, `3` → push `7`; pop `(` | `[ 7 ]` | `[]` |
| 6 | `*` | `operators` is empty; push `*` | `[ 7 ]` | `[ * ]` |
| 7 | `2` | Push `2` onto `values` | `[ 7, 2 ]` | `[ * ]` |
| 8 | `EOF` | Drain `operators`: pop `*`, `2`, `7` → push `14` | **`[ 14 ]`** | `[]` |

### 3.3 Side-by-Side Trade-Off Summary

| Criterion | Approach 1: Infix-to-Postfix + Eval | Approach 2: Two-Stack Direct |
| :--- | :--- | :--- |
| **Passes Over Tokens** | 2 passes (Convert → Evaluate) | **1 pass (Online Reduction)** |
| **Time Complexity** | $\Theta(n)$ | $\Theta(n)$ |
| **Worst-Case Space** | $\Theta(n)$ (always allocates `postfix`) | $O(n)$ (deeply nested parentheses only) |
| **Bounded-Nesting Space (depth $d$)** | $\Theta(n)$ (39,520.8 elements at $N=50\text{k}$) | **$O(d)$ (30.5 elements at $N=50\text{k}$)** |
| **When to Choose** | **Compiled / Cached Formulas:** Convert infix to RPN once, then re-evaluate the same postfix expression many times with changing variable bindings, or emit bytecode/ASTs. | **Single-Shot Calculators & Memory-Constrained Systems:** Evaluate immediately in one pass with minimal heap footprint (~1,296× less auxiliary memory) and instant runtime error reporting. |

---

## 4. System Architecture & Repository Structure

```text
DSA-Expression-Calculator-CaseStudy11/
├── src/
│   ├── evaluator.hpp            # Shared lexical & syntax validator (tokenize), precedence/associativity rules,
│   │                            # std::runtime_error diagnostics (Lexical/Syntax/Math Errors), & EvalMetrics
│   ├── infix_postfix.cpp        # Approach 1: Shunting Yard conversion + Postfix stack evaluation
│   ├── two_stack_direct.cpp     # Approach 2: Dijkstra's Two-Stack single-pass direct evaluator
│   └── main_benchmark.cpp       # 25-case validation driver, 50-run scalability harness (N=100..50000), & CLI
├── scripts/
│   ├── generate_plots.py        # Generates 300 DPI pure monochrome PNG charts from benchmark_metrics.csv
│   └── build_deliverables.py    # Programmatically builds the 5-page monochrome PDF & 4-slide PPTX
├── data/
│   ├── test_results.csv         # Recorded validation outputs, timings, & memory metrics (25/25 PASS)
│   └── benchmark_metrics.csv    # Recorded runtime means/stddevs & auxiliary memory across N=100..50,000
├── visuals/
│   ├── runtime_comparison.png   # Monochrome runtime scalability graph (End-to-End & Core Algorithm)
│   └── memory_comparison.png    # Monochrome log-log auxiliary memory graph (O(n) vs. O(depth))
├── docs/
│   ├── Algorithm_Design_Document.md                      # Formal problem spec, pseudocode, invariants & proofs
│   ├── Analytical_Report_Prince_Singh_150096725168.pdf   # 5-page strict monochrome academic report
│   ├── DSA_Complete_Notes.md                             # Comprehensive Basic-to-Advanced C++11 DSA master guide
│   ├── Presentation_Prince_Singh_150096725168.pptx       # 4-slide visual viva deck with live links
│   └── Viva_Prep_Guide.md                                # Individual viva Q&A + Hinglish code walkthrough
├── .gitignore
└── README.md
```

---

## 5. Edge Cases & Defensive Error Handling

A naive stack calculator crashes on malformed input (`stack::top()` on an empty stack) or silently returns `inf` on division by zero. Our tokenizer and grammatical alternation state machine (`needOperand`) explicitly trap and report every error category via `std::runtime_error`:

| Error Class | Triggering Example(s) | Detection Mechanism |
| :--- | :--- | :--- |
| **Division by Zero (`Math Error`)** | `10 / 0`, `10 / (5 - 2 - 3)`, `25 / (0.1 + 0.2 - 0.3)` | Checked dynamically inside `applyOperator()` using `std::fabs(rhs) < 1e-12`, catching both literal zero and IEEE 754 floating-point cancellation near zero. |
| **Unbalanced Brackets (`Syntax Error`)** | `((2 + 3) * 4`, `2 + 3) * 4` | Unexpected `)` triggers `parenDepth < 0` check (`extra ')'`); leftover `(` at EOF fails via `parenDepth > 0` or `prevOpenParen` (`missing ')'` / `unclosed '('`). |
| **Empty Parentheses & Empty Input (`Syntax Error`)** | `5 + () * 2`, `"   \t  "` | Empty token list throws `"Syntax Error: Empty input expression"`; `)` immediately following `(` (`prevOpenParen`) throws `"Syntax Error: Empty parentheses '()'"`. |
| **Consecutive & Missing Operators (`Syntax Error`)** | `5 + * 3`, `* 5 + 2`, `5 + 3 *`, `5 (2 + 3)` | `needOperand` alternates strictly between operand and binary operator. Consecutive operators, leading/trailing operators, or missing operators before `(` fail immediately. |
| **Invalid Characters & Malformed Numbers (`Lexical Error`)** | `5 + a * 2`, `3.1.4`, `.` | `tokenize()` rejects non-numeric/non-operator symbols, multiple decimal points, trailing dots, or standalone dots before evaluation begins. |

---

## 6. Experimental Validation & Performance Benchmarks

All experiments below were compiled with `g++ -std=c++11 -O2 -Wall -Wextra` and measured directly on Apple Silicon (macOS).

### 6.1 Validation Test Matrix (`data/test_results.csv` — 25/25 PASS)

| Test ID | Category | Expression | Expected Output | Approach 1 Output | Approach 2 Output | Status |
| :---: | :--- | :--- | :--- | :--- | :--- | :---: |
| 1 | Basic Operations | `12 + 8 - 4` | `16` | `16` | `16` | **PASS** |
| 2 | Operator Precedence | `2 + 3 * 4 - 6 / 2` | `11` | `11` | `11` | **PASS** |
| 3 | Left Associativity | `20 - 5 - 3` | `12` | `12` | `12` | **PASS** |
| 4 | Division Associativity | `48 / 6 / 2` | `4` | `4` | `4` | **PASS** |
| 5 | Parentheses Override | `(2 + 3) * (4 - 1)` | `15` | `15` | `15` | **PASS** |
| 6 | Nested Parentheses | `((((10 + 2) * 3) - 6) / (2 + 3))` | `6` | `6` | `6` | **PASS** |
| 7 | Floating-Point & Multi | `125.5 + 24.5 * 2.0 - 10.25 / 0.5` | `154` | `154` | `154` | **PASS** |
| 8 | Floating Division | `7 / 2 + 1 / 4` | `3.75` | `3.75` | `3.75` | **PASS** |
| 9 | Arbitrary Whitespace | `"  \t 12  +  \n ( 8 * 3 ) - 4  "` | `32` | `32` | `32` | **PASS** |
| 10 | Boundary Single Num | `42` | `42` | `42` | `42` | **PASS** |
| 11 | Boundary Wrapped Num | `((( 7.5 )))` | `7.5` | `7.5` | `7.5` | **PASS** |
| 12 | Long Chained Expr | `1 + 2 * 3 - 4 / 2 + ... + 16 * 2 - 18` | `92` | `92` | `92` | **PASS** |
| 13 | Deep Precedence Mix | `100 - (20 + 30 * (2 + 1)) / 5` | `78` | `78` | `78` | **PASS** |
| 14 | Direct Div By Zero | `10 / 0` | `Division by zero` | `Math Error: Division by zero` | `Math Error: Division by zero` | **PASS** |
| 15 | Computed Div By Zero | `10 / (5 - 2 - 3)` | `Division by zero` | `Math Error: Division by zero` | `Math Error: Division by zero` | **PASS** |
| 16 | Float Cancel Div Zero | `25 / (0.1 + 0.2 - 0.3)` | `Division by zero` | `Math Error: Division by zero` | `Math Error: Division by zero` | **PASS** |
| 17 | Unbalanced Missing `)` | `((2 + 3) * 4` | `Unbalanced parentheses` | `Syntax Error: Unbalanced parentheses: missing ')'` | `Syntax Error: Unbalanced parentheses: missing ')'` | **PASS** |
| 18 | Unbalanced Extra `)` | `2 + 3) * 4` | `Unbalanced parentheses` | `Syntax Error: Unbalanced parentheses: extra ')'` | `Syntax Error: Unbalanced parentheses: extra ')'` | **PASS** |
| 19 | Empty Parentheses | `5 + () * 2` | `Empty parentheses` | `Syntax Error: Empty parentheses '()'` | `Syntax Error: Empty parentheses '()'` | **PASS** |
| 20 | Empty Input String | `"   \t  "` | `Empty input` | `Syntax Error: Empty input expression` | `Syntax Error: Empty input expression` | **PASS** |
| 21 | Consecutive Operators | `5 + * 3` | `Consecutive operators` | `Syntax Error: Consecutive operators` | `Syntax Error: Consecutive operators` | **PASS** |
| 22 | Missing Leading Opnd | `* 5 + 2` | `Missing operand` | `Syntax Error: Missing operand` | `Syntax Error: Missing operand` | **PASS** |
| 23 | Missing Trailing Opnd | `5 + 3 *` | `Missing operand` | `Syntax Error: Missing operand at end` | `Syntax Error: Missing operand at end` | **PASS** |
| 24 | Invalid Character | `5 + a * 2` | `Invalid character` | `Lexical Error: Invalid character 'a'` | `Lexical Error: Invalid character 'a'` | **PASS** |
| 25 | Missing Operator | `5 (2 + 3)` | `Missing operator` | `Syntax Error: Missing operator before '('` | `Syntax Error: Missing operator before '('` | **PASS** |

### 6.2 Scalability Benchmark Table (`data/benchmark_metrics.csv` — 50 Iterations per Size)

| Input Size (`N` Tokens) | Approach 1 Runtime (Total `us`) | Approach 2 Runtime (Total `us`) | Approach 1 Core Algo (`us`) | Approach 2 Core Algo (`us`) | Approach 1 Peak Memory | Approach 2 Peak Memory |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| **100** | 5.84 (±1.12) | 5.50 (±0.96) | 2.52 | 2.13 | 86.0 elems (2,617.1 B) | 15.0 elems (59.0 B) |
| **500** | 24.92 (±4.81) | 23.28 (±4.21) | 11.14 | 9.66 | 404.2 elems (12,727.8 B) | 22.8 elems (86.6 B) |
| **1,000** | 43.50 (±7.17) | 41.37 (±7.37) | 20.21 | 17.71 | 800.8 elems (25,400.5 B) | 24.5 elems (93.1 B) |
| **5,000** | 158.95 (±34.06) | 148.03 (±26.15) | 73.96 | 64.59 | 3,963.2 elems (126,561.0 B) | 27.8 elems (107.6 B) |
| **10,000** | 202.96 (±20.42) | 187.47 (±16.67) | 96.80 | 82.53 | 7,914.8 elems (253,003.0 B) | 28.8 elems (112.5 B) |
| **50,000** | **863.68 (±25.10)** | **800.93 (±26.38)** | **417.58** | **355.83** | **39,520.8 elems (1,264,373.9 B)** | **30.5 elems (119.7 B)** |

### 6.3 Analytical Graphs & Interpretation

![Runtime Scalability Comparison](visuals/runtime_comparison.png)

- **Linear $O(n)$ Runtime Scaling:** Both approaches track cleanly along a linear slope (~0.016–0.017 us/token end-to-end; **863.68 us** vs. **800.93 us** at `N = 50,000`). Excluding the shared lexical scanner (~52–56% of total runtime), core stack evaluation takes **417.58 us** (Approach 1) vs. **355.83 us** (Approach 2), confirming aggregate $\Theta(n)$ work with Approach 2 running ~15% faster by avoiding the second pass.

![Peak Auxiliary Memory Comparison](visuals/memory_comparison.png)

- **Auxiliary Space Divergence ($O(n)$ vs. $O(\text{depth})$) & Worst-Case Stress Test:** On a log-log scale, Approach 1 grows strictly linearly with input size (reaching **39,520.8 elements / ~1.21 MB** at `N = 50,000`) because it must materialize the entire postfix vector before Phase 2 starts. By contrast, Approach 2 reduces expressions eagerly whenever `prec(top) >= prec(curOp)`, keeping its combined `values + operators` stack size bounded by nesting depth (**15.0 to 30.5 elements / 59.0 B to 119.7 B**) — a **1,296× reduction in auxiliary elements**. Under a pathological **2,000-level deep-nested stress test** (`~10k` tokens), Approach 2 also scales linearly to **2,003 elements** vs. Approach 1's **4,003 elements**, confirming the $O(n)$ worst-case bound.

---

## 7. Quick Start: How to Build & Run Locally

### Prerequisites
- C++11 compiler (`g++` or `clang++`)
- Python 3.9+ with `matplotlib`, `reportlab`, `python-pptx`, `pypdf` (only needed to regenerate charts/PDF/PPTX)

### Compile & Execute (macOS / Linux)
```bash
git clone https://github.com/PRINCE7021/DSA-Expression-Calculator-CaseStudy11.git
cd DSA-Expression-Calculator-CaseStudy11

# 1. Compile with strict C++11 flags (zero warnings)
mkdir -p build
g++ -std=c++11 -O2 -Wall -Wextra -pedantic \
    src/infix_postfix.cpp src/two_stack_direct.cpp src/main_benchmark.cpp \
    -o build/calc_bench

# 2. Run the 25-case validation suite & 50-run scalability benchmarks (writes CSVs to data/)
./build/calc_bench

# 3. Evaluate any custom infix expression directly from the CLI
./build/calc_bench --eval "((12.5 + 7.5) * 3 - 10) / 5"

# 4. Regenerate monochrome PNG plots and academic deliverables (optional)
python3 scripts/generate_plots.py
python3 scripts/build_deliverables.py
```

---

## 8. Project Deliverables & Documentation Links

- **Individual Viva Preparation Guide (Q&A + Hinglish Walkthrough):**  
  [Viva Prep Guide](docs/Viva_Prep_Guide.md)
- **Master C++11 DSA Study Guide (11 Modules — Foundations to DP & Graphs):**  
  [Complete DSA Notes (Basic to Advanced)](docs/DSA_Complete_Notes.md)
- **Algorithm Design Document (Pseudocode, Invariants & Complexity Proofs):**  
  [Algorithm Design Document](docs/Algorithm_Design_Document.md)
- **Final Analytical Report (5 Pages, Strict Monochrome Black-and-White PDF):**  
  [Analytical Report (PDF)](docs/Analytical_Report_Prince_Singh_150096725168.pdf)
- **Summary Viva Presentation (4 Slides with Embedded Charts & Hyperlinks):**  
  [Summary Presentation (PPTX)](docs/Presentation_Prince_Singh_150096725168.pptx)
- **Raw Experimental Telemetry:**  
  [Validation Results CSV](data/test_results.csv) | [Scalability Benchmark CSV](data/benchmark_metrics.csv)
