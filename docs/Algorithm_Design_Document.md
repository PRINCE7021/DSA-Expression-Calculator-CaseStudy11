# Algorithm Design Document — Case Study No. 11: Expression Calculator

**Course:** Data Structures and Algorithm II (Semester III : Sprint II)  
**Program:** B.Tech CSE (2025–2029)  
**Institution:** ITM Skills University, School of Future Tech, Kharghar, Navi Mumbai  
**Student:** Prince Singh | **Roll Number:** 150096725168  
**Repository:** [https://github.com/PRINCE7021/DSA-Expression-Calculator-CaseStudy11](https://github.com/PRINCE7021/DSA-Expression-Calculator-CaseStudy11)

---

## 1. Problem Definition

Design, implement, validate, and benchmark a standalone C++11 arithmetic expression calculator capable of parsing and evaluating arbitrary infix expressions containing numeric literals (multi-digit integers and floating-point decimals), the four binary arithmetic operators (`+`, `-`, `*`, `/`), nested parentheses `((...))`, and arbitrary whitespace, **without** invoking any built-in expression evaluator (`eval`, scripting engines, or external parser generators).

Two canonical stack-based parsing paradigms are investigated and compared head-to-head:
1. **Approach 1 — Shunting Yard Infix-to-Postfix Conversion + Postfix Stack Evaluation** (two-phase pipeline).
2. **Approach 2 — Dijkstra's Two-Stack Direct Infix Evaluator** (single-pass online evaluation using separate `values` and `operators` stacks).

---

## 2. Explicit System Assumptions & Grammar Rules

To ensure deterministic, unambiguous behavior across both algorithms, the following formal specifications are established before parsing:

1. **Numeric Representation & Arithmetic:** All numeric literals are parsed via `std::strtod` into IEEE 754 double-precision floating-point (`double`). Division (`/`) always performs floating-point division (e.g., `7 / 2 = 3.5`).
2. **Binary Operator Grammar:** `+`, `-`, `*`, and `/` are strictly **binary infix operators**. Unary signs (such as `-5`) are excluded from the binary grammar so that malformed expressions like `* 5 + 2` or `5 + * 3` are deterministically rejected as syntax errors; negative values are expressed as `(0 - 5)`.
3. **Precedence Hierarchy:**
   - Level 2 (Higher): `*`, `/`
   - Level 1 (Lower): `+`, `-`
   - Level 0 (Sentinel/Delimiter): `(`
4. **Associativity & Tie-Breaking:** All four operators are **left-associative**. When an incoming operator `op_cur` has precedence `<=` the operator `op_top` on top of the operator stack (within the current parenthesis frame), `op_top` is popped and emitted/reduced first. This guarantees `20 - 5 - 3 = (20 - 5) - 3 = 12` and `48 / 6 / 2 = (48 / 6) / 2 = 4`.
5. **Parentheses Override:** An opening `(` establishes an isolated precedence barrier on the operator stack; operators inside `(...)` never pop past `(`, and `)` forces complete reduction of all operators up to the matching `(`.
6. **Whitespace & Delimitation:** Arbitrary spaces, tabs, and newlines are skipped during lexical tokenization. Implicit multiplication (e.g., `5 (2 + 3)`) is disallowed and flagged as a missing-operator `SyntaxError`.
7. **Error Detection & Division-by-Zero Guard:**
   - **Lexical Errors:** Unrecognized characters (`5 + a`), standalone dots (`.`), or multiple decimal points (`3.1.4`).
   - **Syntax Errors:** Empty input, empty parentheses `()`, unbalanced `(` or `)`, consecutive operators (`5 + * 3`), missing leading/trailing operands (`* 5 + 2`, `5 +`), or missing operators (`5 (2 + 3)`).
   - **Math Errors:** Division where `rhs == 0.0` or `|rhs| < 1e-12` (protects against both literal `10 / 0`, computed zero `10 / (5 - 2 - 3)`, and IEEE 754 cancellation `25 / (0.1 + 0.2 - 0.3)`).

---

## 3. Algorithms & Pseudocode

### 3.1 Shared Lexical Analyzer (`tokenize`)

```text
ALGORITHM Tokenize(expr):
    tokens <- empty list
    i <- 0
    WHILE i < length(expr):
        IF isWhitespace(expr[i]): i <- i + 1; CONTINUE
        IF isDigit(expr[i]) OR expr[i] == '.':
            Scan contiguous digits and at most one '.'
            Validate at least one digit and no trailing '.'
            tokens.append(NUMBER(strtod(substring)))
        ELSE IF expr[i] IN {'+', '-', '*', '/'}:
            tokens.append(OPERATOR(expr[i])); i <- i + 1
        ELSE IF expr[i] == '(' OR expr[i] == ')':
            tokens.append(LPAREN / RPAREN); i <- i + 1
        ELSE:
            THROW LexicalError("Invalid character")
    IF tokens is empty: THROW SyntaxError("Empty input")
    RETURN tokens
```

### 3.2 Approach 1: Shunting Yard Infix-to-Postfix + Postfix Evaluation

```text
ALGORITHM EvaluateInfixPostfix(tokens):
    // Phase 1: Infix -> Postfix (Shunting Yard)
    postfix <- empty vector
    opStack <- empty stack
    expectOperand <- TRUE

    FOR each tok IN tokens:
        IF tok is NUMBER:
            ASSERT expectOperand == TRUE
            postfix.push_back(tok)
            expectOperand <- FALSE
        ELSE IF tok is LPAREN:
            ASSERT expectOperand == TRUE
            opStack.push(tok)
            expectOperand <- TRUE
        ELSE IF tok is RPAREN:
            ASSERT expectOperand == FALSE AND prev != LPAREN
            WHILE NOT opStack.empty() AND opStack.top() != LPAREN:
                postfix.push_back(opStack.pop())
            IF opStack.empty(): THROW SyntaxError("Unexpected ')'")
            opStack.pop() // discard '('
            expectOperand <- FALSE
        ELSE IF tok is OPERATOR:
            ASSERT expectOperand == FALSE
            WHILE NOT opStack.empty() AND opStack.top() is OPERATOR
                  AND prec(opStack.top()) >= prec(tok):
                postfix.push_back(opStack.pop())
            opStack.push(tok)
            expectOperand <- TRUE

    ASSERT expectOperand == FALSE
    WHILE NOT opStack.empty():
        IF opStack.top() == LPAREN: THROW SyntaxError("Missing ')'")
        postfix.push_back(opStack.pop())

    // Phase 2: Postfix Stack Evaluation
    evalStack <- empty stack
    FOR each tok IN postfix:
        IF tok is NUMBER:
            evalStack.push(tok.value)
        ELSE:
            rhs <- evalStack.pop()
            lhs <- evalStack.pop()
            evalStack.push(ApplyOperator(lhs, rhs, tok.op))

    RETURN evalStack.pop()
```

### 3.3 Approach 2: Dijkstra's Two-Stack Direct Evaluator

```text
ALGORITHM EvaluateTwoStack(tokens):
    values <- empty stack<double>
    operators <- empty stack<char>
    expectOperand <- TRUE

    PROCEDURE ReduceTop():
        op  <- operators.pop()
        rhs <- values.pop()
        lhs <- values.pop()
        values.push(ApplyOperator(lhs, rhs, op))

    FOR each tok IN tokens:
        IF tok is NUMBER:
            ASSERT expectOperand == TRUE
            values.push(tok.value)
            expectOperand <- FALSE
        ELSE IF tok is LPAREN:
            ASSERT expectOperand == TRUE
            operators.push('(')
            expectOperand <- TRUE
        ELSE IF tok is RPAREN:
            ASSERT expectOperand == FALSE AND prev != LPAREN
            WHILE NOT operators.empty() AND operators.top() != '(':
                ReduceTop()
            IF operators.empty(): THROW SyntaxError("Unexpected ')'")
            operators.pop() // discard '('
            expectOperand <- FALSE
        ELSE IF tok is OPERATOR:
            ASSERT expectOperand == FALSE
            WHILE NOT operators.empty() AND operators.top() != '('
                  AND prec(operators.top()) >= prec(tok.op):
                ReduceTop()
            operators.push(tok.op)
            expectOperand <- TRUE

    ASSERT expectOperand == FALSE
    WHILE NOT operators.empty():
        IF operators.top() == '(': THROW SyntaxError("Missing ')'")
        ReduceTop()

    RETURN values.pop()
```

---

## 4. Correctness Reasoning & Stack Invariants

Both algorithms preserve three fundamental invariants throughout execution over $n$ tokens:

1. **Grammatical Alternation Invariant (`expectOperand`):**
   - Outside parentheses, every valid binary expression alternates strictly between an operand (number or parenthesized subexpression) and a binary operator.
   - `expectOperand` starts `TRUE`, flips to `FALSE` upon consuming a `NUMBER` or closing `)`, and flips back to `TRUE` upon consuming an `OPERATOR` or opening `(`. Any violation raises a `SyntaxError` immediately at the offending token position.

2. **Monotonic Precedence Invariant (Operator Stack):**
   - Within every contiguous segment between `(` delimiters on the operator stack (`opStack` in Approach 1; `operators` in Approach 2), operator precedences are **strictly increasing** from bottom to top:
     $$\text{prec}(op_1) < \text{prec}(op_2) < \dots < \text{prec}(op_k)$$
   - Why strictly increasing? Because whenever an incoming operator `op_cur` satisfies `prec(top) >= prec(op_cur)` (due to left-associativity of equal-precedence operators), `top` is popped and emitted/reduced *before* `op_cur` is pushed. Consequently, with two precedence levels (`{+, -}` at 1 and `{*, /}` at 2), at most **two** operators can ever reside concurrently in a single unparenthesized frame!

3. **Value–Operator Conservation Invariant (Approach 2 & Postfix Eval):**
   - In Approach 2, after processing a prefix ending in an operand (`expectOperand == FALSE`), let $O_{\text{bin}}$ be the count of binary operators currently on `operators` (excluding `'('` markers). Then the `values` stack holds exactly $O_{\text{bin}} + 1$ reduced subexpression values.
   - Every call to `ReduceTop()` pops 1 binary operator and 2 values and pushes 1 value, decreasing both $|O_{\text{bin}}|$ and $|V|$ by 1 and preserving $|V| = |O_{\text{bin}}| + 1$. Upon draining all operators at EOF, $|O_{\text{bin}}| = 0 \implies |V| = 1$, yielding the exact expression value.
   - In Approach 1, every binary operator pushed to `postfix` corresponds to an exact reduction of its two preceding sub-expressions in Phase 2, inducing the exact same expression tree as Approach 2.

---

## 5. Time & Space Complexity Analysis

Let $n$ be the number of tokens in the expression, $m \le n$ be the number of non-parenthesis tokens in the postfix stream, and $d$ be the maximum nesting depth of parentheses (`(`).

| Metric | Approach 1: Infix-to-Postfix + Eval | Approach 2: Two-Stack Direct |
| :--- | :---: | :---: |
| **Tokenization Time** | $\Theta(L)$ where $L = \text{input chars}$ | $\Theta(L)$ where $L = \text{input chars}$ |
| **Core Algorithm Time (Worst & Avg)** | $\Theta(n)$ | $\Theta(n)$ |
| **Passes Over Tokens** | 2 passes (Shunting Yard + Postfix Eval) | 1 pass (Online evaluation) |
| **Auxiliary Space (Worst Case)** | $\Theta(n)$ (always allocates full `postfix`) | $\Theta(n)$ (e.g., $n/3$ nested `((...))`) |
| **Auxiliary Space (Bounded Nesting $d$)** | $\Theta(n)$ (still stores $m = \Theta(n)$ tokens) | $\Theta(d)$ ($\le 3d$ elements total) |
| **Cache / Allocation Overhead** | Higher (`vector<Token>` buffer of size $m$) | Minimal (tiny stack footprints fit in L1 cache) |
| **Implementation Complexity** | Moderate (65 LOC, 2 sequential loops + buffer) | Low (56 LOC, 1 loop + `reduce()` helper) |

### Proof of $\Theta(n)$ Time Complexity
In both algorithms, each token is inspected once in the main loop (`O(n)` iterations). Every operator or `'('` is pushed onto the operator stack **at most once** and popped **at most once**. In Approach 1, each of the $m \le n$ postfix tokens is pushed onto `evalStack` or popped twice in Phase 2 (`O(m)`). In Approach 2, each binary operator triggers `ReduceTop()` exactly once (`O(n)`). By amortized aggregate analysis, total work across all stack operations is strictly $\Theta(n)$.

### Explanation of Auxiliary Space Divergence
Although both algorithms share an $O(n)$ asymptotic worst-case space bound (for pathological inputs such as $(((1+1)+1)\dots)$ with nesting depth $d = \Theta(n)$), their **realistic space behavior differs dramatically**:
- **Approach 1** must materialize the entire `postfix` buffer of length $m \approx 0.79n$ before Phase 2 can begin, forcing $\Theta(n)$ auxiliary memory on *every* input.
- **Approach 2** evaluates eagerly whenever `prec(top) >= prec(cur)`. Because there are only 2 precedence levels, each parenthesis frame holds at most 2 pending operators and 3 values, bounding peak auxiliary elements by $\approx 3(d + 1) = O(d)$. For $N = 50{,}000$ tokens with $d \le 6$, Approach 2 uses ~30.5 auxiliary elements (~120 B) versus Approach 1's ~39,521 elements (~1.26 MB).
