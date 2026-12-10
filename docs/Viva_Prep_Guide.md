# Individual Viva Preparation Guide — Case Study No. 11: Expression Calculator

**Student:** Prince Singh | **Roll No:** `150096725168` | **Course:** Data Structures and Algorithm II (Semester III : Sprint II)  
**Institution:** ITM Skills University — School of Future Tech, Kharghar, Navi Mumbai  

---

## 1. 60-Second Elevator Pitch (Viva Opening)
> *"Sir/Ma'am, in Case Study No. 11, we built an arithmetic expression calculator in C++11 completely from scratch—supporting `+`, `-`, `*`, `/`, decimals, nested parentheses, and arbitrary whitespace—without any built-in `eval()`. We compared **Approach 1 (Shunting Yard Infix-to-Postfix + Postfix Evaluation)** against **Approach 2 (Dijkstra's Two-Stack Direct Evaluator)**. Both achieve 25/25 validation pass rate and $\Theta(n)$ linear runtime (**863.68 us** vs. **800.93 us** at 50,000 tokens), while **Approach 2 is our recommended winner** because it runs ~15% faster in core evaluation (**355.83 vs. 417.58 us**) and reduces peak auxiliary memory by **1,296×** (**30.5 vs. 39,520.8 elements**)."*

---

## 2. Line-by-Line Code Walkthrough (Easy Hinglish Summary)

1. **`src/evaluator.hpp` (70 lines — Tokenizer & Rules):**
   - `precedence(op)`: `*` aur `/` ko priority `2` aur `+` aur `-` ko priority `1` deta hai.
   - `applyOperator(lhs, rhs, op)`: Binary operation solve karta hai; `/` mein `std::fabs(rhs) < 1e-12` check karke zero ya floating-point cancellation division (`0.1 + 0.2 - 0.3`) rokta hai.
   - `tokenize(expr)`: Ek pass mein spaces skip karke numbers, operators, `(`, `)` banata hai, aur `needOperand`, `prevOpenParen`, `prevOp`, `parenDepth` flags se saare syntax/lexical errors pakadta hai.
2. **`src/infix_postfix.cpp` (65 lines — Approach 1, 2 Passes):**
   - **Pass 1:** `opStack` se infix tokens ko `postfix` vector mein convert karta hai (`>=` left-associativity rule).
   - **Pass 2:** `postfix` scan karke `valStack` se solve karta hai (pehle `rhs` pop hota hai, phir `lhs`).
3. **`src/two_stack_direct.cpp` (56 lines — Approach 2, 1 Pass):**
   - Do stacks (`values` aur `operators`) ek saath chalte hain; koi `postfix` vector nahi banta.
   - `)` ya lower/equal precedence operator aane par `reduceTop()` turant 1 operator + 2 values pop karke solve karta hai.

---

## 3. Top 10 Examiner Viva Questions & Crisp Answers

1. **Q: Why did you choose Stacks instead of Arrays or Queues?**  
   **A:** Parentheses and operator precedence follow **LIFO (Last-In, First-Out)** order: the most recently opened `(` must close first, and higher-precedence `*` / `/` must complete before deferred `+` / `-`.

2. **Q: Why pop when `prec(top) >= prec(curOp)` instead of strictly `>`?**  
   **A:** Because `+`, `-`, `*`, `/` are **left-associative**. Using `>=` pops earlier equal-precedence operators first so `20 - 5 - 3 = (20 - 5) - 3 = 12` instead of `18`. (For right-associative `^`, we would use `>`.)

3. **Q: Why check `std::fabs(rhs) < 1e-12` instead of `rhs == 0.0`?**  
   **A:** In IEEE 754 `double`, `0.1 + 0.2 - 0.3` evaluates to `~5.55e-17` rather than `0.0`. The `1e-12` epsilon catches both literal `10 / 0` and floating-point cancellation `25 / (0.1 + 0.2 - 0.3)`.

4. **Q: Why does Approach 2 use 1,296× less auxiliary memory at $N=50{,}000$?**  
   **A:** Approach 1 must materialize the full `postfix` vector (~39,521 tokens) before Phase 2 starts ($\Theta(n)$ space always). Approach 2 reduces eagerly, so inside any unparenthesized frame at most 2 operators and 3 values wait — keeping typical memory $O(\text{depth}) \approx 30.5$ elements (119.7 B).

5. **Q: Which input pattern causes poor performance / $O(n)$ space even in Approach 2?**  
   **A:** Pathological deeply nested parentheses (`((((1+1)+1)...)))` at `depth = 2,000`), where `(` blocks eager reduction and Approach 2's stacks also grow linearly to `2,003` elements ($O(n)$ worst-case space).

6. **Q: When would you still choose Approach 1 (Infix-to-Postfix)?**  
   **A:** When an expression is compiled once into Postfix (RPN) and re-evaluated thousands of times across changing variable bindings (e.g., spreadsheets, formula engines, bytecode VMs).

7. **Q: How does Implementation Complexity compare?**  
   **A:** Approach 2 is simpler (**56 LOC**, 1 loop + `reduceTop()` lambda) and catches `Math Error` immediately, whereas Approach 1 requires **65 LOC**, 2 sequential loops, and an intermediate `postfix` vector.

8. **Q: Why pop `rhs` before `lhs`?**  
   **A:** Stacks are LIFO: `lhs` is pushed first and `rhs` second, so `top()` is `rhs`. Popping `rhs` first ensures `lhs - rhs` and `lhs / rhs` preserve operand order.

9. **Q: How would you add unary minus (`-5 + 3`)?**  
   **A:** Whenever `expr[i] == '-'` and `needOperand == true` (start of input, after `(`, or after an operator), emit `0` before `-` or handle unary `NEG` with precedence 3.

10. **Q: Why alternate algorithm order (`it % 2`) in `main_benchmark.cpp`?**  
    **A:** To prevent L1/L2 CPU cache warming from unfairly favoring whichever algorithm runs second across the 50 timed iterations.
