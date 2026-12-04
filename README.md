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
| **Bounded-Nesting Space (depth $d$)** | $\Theta(n)$ (~39,500 elements at $N=50\text{k}$) | **$O(d)$ (~30.8 elements at $N=50\text{k}$)** |
| **When to Choose** | **Compiled / Cached Formulas:** Convert infix to RPN once, then re-evaluate the same postfix expression many times with changing variable bindings, or emit bytecode/ASTs. | **Single-Shot Calculators & Memory-Constrained Systems:** Evaluate immediately in one pass with minimal heap footprint (~1,283× less auxiliary memory) and instant runtime error reporting. |

---

## 4. System Architecture & Repository Structure

```text
DSA-Expression-Calculator-CaseStudy11/
├── src/
│   ├── evaluator.hpp            # Shared lexical scanner (tokenize), precedence/associativity rules,
│   │                            # custom exception hierarchy (LexicalError/SyntaxError/MathError), & EvalMetrics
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
│   └── Presentation_Prince_Singh_150096725168.pptx       # 4-slide academic viva deck with live links
├── .gitignore
└── README.md
```

---

## 5. Edge Cases & Defensive Error Handling

A naive stack calculator crashes on malformed input (`stack::top()` on an empty stack) or silently returns `inf` on division by zero. Our tokenizer and grammatical alternation state machine (`expectOperand`) explicitly trap and report every error category with its character position:

| Error Class | Triggering Example(s) | Detection Mechanism |
| :--- | :--- | :--- |
| **Division by Zero (`MathError`)** | `10 / 0`, `10 / (5 - 2 - 3)`, `25 / (0.1 + 0.2 - 0.3)` | Checked dynamically inside `applyOperator()` using `rhs == 0.0 \|\| std::fabs(rhs) < 1e-12`, catching both literal zero and IEEE 754 floating-point cancellation near zero. |
| **Unbalanced Brackets (`SyntaxError`)** | `((2 + 3) * 4`, `2 + 3) * 4` | Unexpected `)` triggers empty-stack failure when searching for `(`; leftover `(` on the operator stack at EOF throws a missing-`)` error. |
| **Empty Parentheses & Empty Input (`SyntaxError`)** | `5 + () * 2`, `"   \t  "` | Empty token list throws `"Empty input expression"`; `)` immediately following `(` (`prevWasLParen`) throws `"Empty parentheses '()'"`. |
| **Consecutive & Missing Operators (`SyntaxError`)** | `5 + * 3`, `* 5 + 2`, `5 + 3 *`, `5 (2 + 3)` | `expectOperand` alternates strictly between operand and binary operator. Consecutive operators, leading/trailing operators, or missing operators before `(` fail immediately. |
| **Invalid Characters & Malformed Numbers (`LexicalError`)** | `5 + a * 2`, `3.1.4`, `.` | `tokenize()` rejects non-numeric/non-operator symbols, multiple decimal points, or standalone dots before parsing starts. |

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
| 14 | Direct Div By Zero | `10 / 0` | `Division by zero` | `Math Error: Division by zero (or near-zero denominator < 1e-12)` | `Math Error: Division by zero (or near-zero denominator < 1e-12)` | **PASS** |
| 15 | Computed Div By Zero | `10 / (5 - 2 - 3)` | `Division by zero` | `Math Error: Division by zero (or near-zero denominator < 1e-12)` | `Math Error: Division by zero (or near-zero denominator < 1e-12)` | **PASS** |
| 16 | Float Cancel Div Zero | `25 / (0.1 + 0.2 - 0.3)` | `Division by zero` | `Math Error: Division by zero (or near-zero denominator < 1e-12)` | `Math Error: Division by zero (or near-zero denominator < 1e-12)` | **PASS** |
| 17 | Unbalanced Missing `)` | `((2 + 3) * 4` | `Unbalanced parentheses` | `Syntax Error: Unbalanced parentheses: missing closing ')'` | `Syntax Error: Unbalanced parentheses: missing closing ')'` | **PASS** |
| 18 | Unbalanced Extra `)` | `2 + 3) * 4` | `Unbalanced parentheses` | `Syntax Error: Unbalanced parentheses: unexpected ')' at position 5` | `Syntax Error: Unbalanced parentheses: unexpected ')' at position 5` | **PASS** |
| 19 | Empty Parentheses | `5 + () * 2` | `Empty parentheses` | `Syntax Error: Empty parentheses '()' at position 5` | `Syntax Error: Empty parentheses '()' at position 5` | **PASS** |
| 20 | Empty Input String | `"   \t  "` | `Empty input` | `Syntax Error: Empty input expression` | `Syntax Error: Empty input expression` | **PASS** |
| 21 | Consecutive Operators | `5 + * 3` | `Consecutive operators` | `Syntax Error: Consecutive operators before '*' at position 4` | `Syntax Error: Consecutive operators before '*' at position 4` | **PASS** |
| 22 | Missing Leading Opnd | `* 5 + 2` | `Missing operand` | `Syntax Error: Missing operand before operator '*' at position 0` | `Syntax Error: Missing operand before operator '*' at position 0` | **PASS** |
| 23 | Missing Trailing Opnd | `5 + 3 *` | `Missing operand` | `Syntax Error: Missing operand at end of expression` | `Syntax Error: Missing operand at end of expression` | **PASS** |
| 24 | Invalid Character | `5 + a * 2` | `Invalid character` | `Lexical Error: Invalid character 'a' at position 4` | `Lexical Error: Invalid character 'a' at position 4` | **PASS** |
| 25 | Missing Operator | `5 (2 + 3)` | `Missing operator` | `Syntax Error: Missing operator before '(' at position 2` | `Syntax Error: Missing operator before '(' at position 2` | **PASS** |

### 6.2 Scalability Benchmark Table (`data/benchmark_metrics.csv` — 50 Iterations per Size)

| Input Size (`N` Tokens) | Approach 1 Runtime (Total `us`) | Approach 2 Runtime (Total `us`) | Approach 1 Core Algo (`us`) | Approach 2 Core Algo (`us`) | Approach 1 Peak Memory | Approach 2 Peak Memory |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| **100** | 5.71 (±1.84) | 5.63 (±1.07) | 2.47 | 2.51 | 86.5 elems (2,628.5 B) | 15.3 elems (59.7 B) |
| **500** | 21.94 (±1.71) | 22.00 (±2.40) | 10.45 | 10.45 | 405.0 elems (12,769.6 B) | 22.1 elems (84.2 B) |
| **1,000** | 44.49 (±6.92) | 43.80 (±5.85) | 22.37 | 22.29 | 798.0 elems (25,311.2 B) | 24.2 elems (92.6 B) |
| **5,000** | 147.85 (±24.04) | 147.38 (±24.52) | 75.13 | 74.87 | 3,958.9 elems (126,409.9 B) | 28.3 elems (110.2 B) |
| **10,000** | 195.82 (±16.13) | 194.53 (±15.64) | 99.97 | 98.86 | 7,914.1 elems (252,972.5 B) | 28.8 elems (112.2 B) |
| **50,000** | **870.82 (±21.51)** | **867.51 (±27.13)** | **448.29** | **444.28** | **39,500.1 elems (1,263,701.4 B)** | **30.8 elems (121.1 B)** |

### 6.3 Analytical Graphs & Interpretation

![Runtime Scalability Comparison](visuals/runtime_comparison.png)

- **Linear $O(n)$ Runtime Scaling:** Both approaches track virtually identically along a clean linear slope (~0.017 us/token end-to-end; ~870.82 us vs. ~867.51 us at `N = 50,000`). Excluding the shared lexical scanner (~49% of total runtime), core stack evaluation takes **448.29 us** (Approach 1) vs. **444.28 us** (Approach 2), confirming aggregate $\Theta(n)$ work because every token is pushed and popped at most once.

![Peak Auxiliary Memory Comparison](visuals/memory_comparison.png)

- **Auxiliary Space Divergence ($O(n)$ vs. $O(\text{depth})$):** On a log-log scale, Approach 1 grows strictly linearly with input size (reaching **39,500.1 elements / ~1.26 MB** at `N = 50,000`) because it must materialize the entire postfix vector before Phase 2 starts. By contrast, Approach 2 reduces expressions eagerly whenever `prec(top) >= prec(curOp)`, keeping its combined `values + operators` stack size bounded by nesting depth (**15.3 to 30.8 elements / 59.7 B to 121.1 B**) — a **1,283× reduction in auxiliary elements**.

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
