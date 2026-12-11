# 🧮 Expression Calculator — Algorithmic Investigation (Case Study No. 11)

![Language](https://img.shields.io/badge/Language-C%2B%2B11-blue.svg)
![Topic](https://img.shields.io/badge/Topic-Stacks%20%26%20Expression%20Parsing-orange.svg)
![Course](https://img.shields.io/badge/Course-DSA%20II%20(Sem%20III%20:%20Sprint%20II)-green.svg)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen.svg)

**Student Name:** Prince Singh  
**Roll Number:** 150096725168  
**Program:** B.Tech CSE (2025–2029)  
**Institution:** School of Future Tech, ITM Skills University, Kharghar, Navi Mumbai  
**GitHub:** [@PRINCE7021](https://github.com/PRINCE7021)

---

## 📌 Table of Contents
1. [Yeh Case Study Kya Hai Aur Kyu Banayi Gayi Hai?](#-1-yeh-case-study-kya-hai-aur-kyu-banayi-gayi-hai)
2. [DSA Ke Konse Concepts Use Kiye Hain?](#-2-dsa-ke-konse-concepts-use-kiye-hain)
3. [Project Kaise Banaya & Dono Methods Kaise Kaam Karte Hain?](#-3-project-kaise-banaya--dono-methods-kaise-kaam-karte-hain)
4. [Kaunsa Method Sabse Accha Tha Aur Kyun?](#-4-kaunsa-method-sabse-accha-tha-aur-kyun)
5. [Edge Cases & Error Handling](#-5-edge-cases--error-handling)
6. [Complete Time & Space Complexity Analysis](#-6-complete-time--space-complexity-analysis)
7. [Repository Structure & Deliverables](#-7-repository-structure--deliverables)
8. [Local Machine Par Kaise Run Karein?](#-8-local-machine-par-kaise-run-karein)

---

## 🎯 1. Yeh Case Study Kya Hai Aur Kyu Banayi Gayi Hai?

### Case Study Kya Hai?
Yeh **Data Structures and Algorithm II (Case Study No. 11)** ka major project hai jiska topic **Stacks & Expression Parsing** hai. Isme humein ek aisa arithmetic calculator algorithm design aur analyze karna hai jo mathematical expressions (jaise `10 + 20 * (3 - 1)`) ko solve kare—**bina kisi built-in function (jaise Python ke `eval()`) ka use kiye**.

### Yeh Kyu Banayi Gayi Hai? (Main Objective)
* **No GUI / No Web App:** Case study sheet mein clearly likha hai ki iska focus koi fancy app banana nahi, balki **algorithmic investigation aur evidence-based analysis** hai.
* **Real-World Problem:** Hum humans jab `3 + 4 * 2` likhte hain (**Infix notation**), toh humein pata hota hai ki `*` pehle solve hoga. Lekin computer string ko left-to-right padhta hai—agar woh seedha `3 + 4` karega toh galat answer (`14` instead of `11`) dega.
* **Goal:** Do alag Stack-based algorithms ko **C++11** mein scratch se implement karna, 15+ test cases (total 25 validation cases) par validate karna, aur $N = 100$ se $50,000$ tokens tak benchmark karke yeh prove karna ki kaunsa algorithm kab best perform karta hai.

---

## 🧠 2. DSA Ke Konse Concepts Use Kiye Hain?

Is project ko build karne ke liye neeche diye gaye core DSA concepts use kiye gaye hain:

| DSA Concept | Yeh Kya Hota Hai? | Is Project Mein Kya Kaam Karta Hai? |
| :--- | :--- | :--- |
| **1. Stack (LIFO)** | *Last-In, First-Out* data structure jisme `push()`, `pop()`, aur `top()` $O(1)$ time mein hote hain. | Nested brackets `((...))` aur pending operators ko hold karta hai taaki sabse inner expression sabse pehle solve ho. |
| **2. Infix vs. Postfix (RPN)** | **Infix:** `A + B` (human-readable).<br>**Postfix:** `A B +` (operator operands ke baad aata hai). | Postfix notation brackets aur precedence rules ki ambiguity khatam kar deta hai jisse single-pass evaluation possible hota hai. |
| **3. Shunting Yard Algorithm** | Edsger Dijkstra ka classical parsing algorithm. | **Approach 1** mein Infix tokens ko operator precedence ke hisaab se Postfix tokens mein convert karta hai. |
| **4. Precedence & Associativity** | **Precedence:** `*`, `/` > `+`, `-`.<br>**Associativity:** Left-to-Right tie-breaker. | Decide karta hai ki `2 + 3 * 4` mein `*` pehle chale, aur `20 - 5 - 3` mein left wala `-` pehle solve ho (`12`). |
| **5. Lexical Tokenization** | Raw string ko meaningful units (tokens) mein todna. | Extra spaces ko ignore karke numbers, operators, aur parentheses ko clean tokens mein convert karta hai (`evaluator.hpp`). |
| **6. Defensive Validation** | Syntax aur runtime math errors pakadna. | Division by zero (`10 / (5 - 5)`), unbalanced brackets, aur consecutive operators (`5 + * 3`) ko bina crash kiye catch karta hai. |

---

## ⚙️ 3. Project Kaise Banaya & Dono Methods Kaise Kaam Karte Hain?

Poore project ko **C++11** mein modular architecture ke saath banaya gaya hai aur high-precision benchmarking ke liye `std::chrono::high_resolution_clock` use kiya gaya hai. Humne **2 alag approaches** implement karke compare kiye:

### 🔹 Method 1: Infix-to-Postfix Conversion + Evaluation (`src/infix_postfix.cpp`)
Yeh **2 passes** mein kaam karta hai (Example: `(3 + 4) * 2`):
1. **Pass 1 (Conversion):** Ek `std::stack<Token>` use karke Infix tokens ko Postfix tokens (`3 4 + 2 *`) mein convert karta hai. Numbers seedha output vector mein jate hain, aur operators stack top ki precedence se compare hokar push/pop hote hain.
2. **Pass 2 (Evaluation):** Ek `std::stack<double>` use karke Postfix vector ko left-to-right scan karta hai—number mile toh push, operator mile toh top 2 values pop karke calculate aur result wapas push (`14`).

### 🔹 Method 2: Two-Stack Direct Evaluator (`src/two_stack_direct.cpp`)
Yeh **single pass** mein kaam karta hai:
1. Do stacks parallel chalte hain: ek `values` stack (`double`) aur ek `operators` stack (`char`).
2. Jaise hi koi closing bracket `)` aata hai ya incoming operator ki precedence stack top wale operator se kam ya barabar hoti hai, turant top operator aur top 2 values pop karke wahi par calculate kar deta hai.
3. Isme koi intermediate Postfix array banane ki zaroorat nahi padti.

---

## 🏆 4. Kaunsa Method Sabse Accha Tha Aur Kyun?

Experimental benchmarking ($N = 100$ se $50,000$ tokens, 50 runs average) aur complexity analysis ke base par:

### ✅ Winner for General Single-Use Evaluation: **Method 2 (Two-Stack Direct Evaluator)**
1. **Single-Pass Execution:** Yeh expression ko sirf **ek baar** scan karta hai, jabki Method 1 ko pehle conversion aur phir evaluation ke liye **do passes** lagte hain.
2. **Lower Peak Auxiliary Memory:** Method 2 mein intermediate Postfix vector store nahi karna padta, isliye realistic aur large expressions par iska memory footprint significantly kam rehta hai (`30.5` elements vs. `39,520.8` elements at $N = 50,000$).
3. **Cleaner Pipeline:** Tokenization ke baad direct evaluation hone se extra vector allocations bach jate hain.

### 🔄 Kab Method 1 (Infix-to-Postfix) Better Hota Hai?
* Agar kisi application (jaise spreadsheet ya mathematical formula engine) mein **ek hi expression ko baar-baar** alag-alag variable values ke saath evaluate karna ho, toh **Method 1** better hai—kyunki Infix-to-Postfix conversion sirf **ek baar** karna padega, aur har evaluation sirf fast Pass 2 chalayega.

---

## 🛡️ 5. Edge Cases & Error Handling

Dono implementations ko **25 validation test cases** (`data/test_results.csv`) par test kiya gaya hai aur dono **25/25 cases** par 100% identical results dete hain:
* **Operator Precedence & Associativity:** `2 + 3 * 4 = 14`, `20 - 5 - 3 = 12`
* **Deeply Nested Parentheses:** `((((1 + 2) * 3) - 4) / 5) = 1`
* **Irregular Whitespace & Decimals:** `"  12.5 +   ( 3 * 4 )  " = 24.5`
* **Boundary Inputs:** Single literal `"42" = 42` aur 50,000-token chained expressions
* **Zero-Crash Error Trapping:**
  * Division by zero: `10 / (5 - 2 - 3)` $\rightarrow$ *Throws descriptive Division by Zero error*
  * Unbalanced brackets: `((2 + 3)` ya `2 + 3)` $\rightarrow$ *Throws Unbalanced Parentheses error*
  * Malformed syntax: `5 + * 3`, `()`, ya `5 + a` $\rightarrow$ *Throws Syntax / Lexical error*

---

## 📊 6. Complete Time & Space Complexity Analysis

Poore project ke har module aur algorithm ki formal asymptotic complexity neeche di gayi hai (jahan $n$ = number of characters / tokens in the expression):

| Component / Algorithm | Time Complexity (Best / Avg / Worst) | Auxiliary Space Complexity | Technical Reason |
| :--- | :---: | :---: | :--- |
| **Lexical Tokenizer (`evaluator.hpp`)** | $O(n)$ | $O(n)$ | Input string ke har character ko ek baar scan karke token list banata hai. |
| **Approach 1: Infix-to-Postfix Conversion** | $O(n)$ | $O(n)$ | Har token operator stack par maximum ek baar `push` aur ek baar `pop` hota hai (amortized $O(1)$ per token). |
| **Approach 1: Postfix Evaluation** | $O(n)$ | $O(n)$ | Postfix vector ke har token ko single left-to-right pass mein evaluate karta hai. |
| **Approach 1: Total (Convert + Evaluate)** | **$O(n)$** | **$O(n)$** | Two-pass linear time ($2n$ steps); operator stack + postfix vector + value stack memory use hoti hai. |
| **Approach 2: Two-Stack Direct Evaluator** | **$O(n)$** | **$O(n)$** | Single-pass linear time; sirf `values` stack aur `operators` stack memory use hoti hai (no intermediate postfix array). |
| **Error & Bracket Validation** | $O(1)$ per token | $O(1)$ | Stack empty checks aur divisor-zero checks constant time mein execute hote hain. |
| **Benchmarking Suite (`N` tokens, `K` runs)** | $O(K \cdot N)$ | $O(N)$ | Har input size $N$ ke liye $K = 50$ iterations run karke average runtime ($\mu s$) aur peak stack depth record karta hai. |

### 📈 Benchmark Visuals
* **Runtime Comparison:** [`visuals/runtime_comparison.png`](visuals/runtime_comparison.png) — Input size $N$ badhne ke saath dono algorithms ka linear $O(n)$ scaling graph.
* **Memory Comparison:** [`visuals/memory_comparison.png`](visuals/memory_comparison.png) — Two-Stack Direct Evaluator ka lower peak auxiliary memory advantage.

![Runtime Comparison](visuals/runtime_comparison.png)
![Memory Comparison](visuals/memory_comparison.png)

---

## 📁 7. Repository Structure & Deliverables

```text
DSA-Expression-Calculator-CaseStudy11/
├── src/
│   ├── evaluator.hpp            # Tokenizer, precedence/associativity rules, error handling
│   ├── infix_postfix.cpp        # Approach 1: Shunting Yard + Postfix Evaluator
│   ├── two_stack_direct.cpp     # Approach 2: Dijkstra's Two-Stack Direct Evaluator
│   └── main_benchmark.cpp       # 25 validation tests + std::chrono benchmarker & CLI
├── scripts/
│   ├── generate_plots.py        # Monochrome analytical charts generator (matplotlib)
│   └── build_deliverables.py    # Automated PDF report & PPTX generator
├── data/
│   ├── test_results.csv         # Validation outputs for all 25 test cases
│   └── benchmark_metrics.csv    # Measured runtime (us) & peak memory metrics
├── visuals/
│   ├── runtime_comparison.png   # Input Size (N) vs Runtime graph
│   └── memory_comparison.png    # Input Size (N) vs Auxiliary Memory graph
├── docs/
│   ├── Algorithm_Design_Document.md
│   ├── Analytical_Report_Prince_Singh_150096725168.pdf
│   ├── Presentation_Prince_Singh_150096725168.pptx
│   ├── DSA_Complete_Notes.md
│   └── Viva_Prep_Guide.md
└── README.md
```

### 📄 Direct Deliverable Links
* [Algorithm Design Document](docs/Algorithm_Design_Document.md)
* [Final Analytical Report (PDF — 5 Pages Monochrome)](docs/Analytical_Report_Prince_Singh_150096725168.pdf)
* [Summary Viva Presentation (PPTX — 4 Slides)](docs/Presentation_Prince_Singh_150096725168.pptx)
* [Master C++11 DSA Study Notes](docs/DSA_Complete_Notes.md)
* [Viva Preparation Guide (Hinglish Q&A)](docs/Viva_Prep_Guide.md)
* [Validation CSV](data/test_results.csv) | [Benchmark Metrics CSV](data/benchmark_metrics.csv)

---

## 🚀 8. Local Machine Par Kaise Run Karein?

### Prerequisites
* **C++11 compiler** (`g++` ya `clang++`)
* **Python 3.9+** with `matplotlib`, `reportlab`, `python-pptx`, `pypdf` *(optional: sirf charts/PDF/PPTX dubara generate karne ke liye)*

### Compile & Execute (macOS / Linux)
```bash
# 1. Repository clone karein
git clone https://github.com/PRINCE7021/DSA-Expression-Calculator-CaseStudy11.git
cd DSA-Expression-Calculator-CaseStudy11

# 2. C++11 code compile karein (strict warnings ke saath)
g++ -std=c++11 -O2 -Wall -Wextra \
    src/main_benchmark.cpp src/infix_postfix.cpp src/two_stack_direct.cpp \
    -o benchmark

# 3. Full 25 validation tests aur 50-run scalability benchmarks chalayein
./benchmark

# 4. Interactive terminal calculator mode (-i) chalayein (type 'exit' to quit)
./benchmark -i

# 5. Kisi bhi custom arithmetic expression ko CLI se directly evaluate karein
./benchmark --eval "((12.5 + 7.5) * 3 - 10) / 5"

# 6. Monochrome charts aur PDF/PPTX deliverables regenerate karein (optional)
python3 scripts/generate_plots.py
python3 scripts/build_deliverables.py
```
