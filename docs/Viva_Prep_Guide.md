# Individual Viva Preparation Guide — Case Study No. 11: Expression Calculator

**Student:** Prince Singh | **Roll No:** `150096725168` | **Course:** Data Structures and Algorithm II (Semester III : Sprint II)  
**Institution:** ITM Skills University — School of Future Tech, Kharghar, Navi Mumbai  

---

## 1. 60-Second Elevator Pitch (Viva Opening)
> *"Sir/Ma'am, in Case Study No. 11, we built an arithmetic expression calculator in C++11 completely from scratch—supporting `+`, `-`, `*`, `/`, decimals, nested parentheses, and arbitrary whitespace—without any built-in `eval()`. We implemented and compared two stack-based algorithms: **Approach 1 (Shunting Yard Infix-to-Postfix + Postfix Evaluation)** and **Approach 2 (Dijkstra's Two-Stack Direct Evaluator)**. Both pass 25/25 edge-case tests and run in $\Theta(n)$ linear time (~817–880 us at 50,000 tokens), but **Approach 2 is our recommended winner** because it eliminates the intermediate postfix vector and reduces auxiliary memory by **1,296×** (30.5 elements vs. 39,520.8 elements at $N=50{,}000$)."*

---

## 2. Line-by-Line Code Walkthrough (Easy Hinglish Summary)

1. **`src/evaluator.hpp` (Tokenizer & Rules):**
   - `precedence(op)`: `*` aur `/` ko level `2` aur `+` aur `-` ko level `1` deta hai.
   - `applyOperator(a, b, op)`: Basic calculation karta hai; `/` mein `std::fabs(b) < 1e-12` check karke division by zero (even `0.1 + 0.2 - 0.3`) rokta hai.
   - `tokenize(s)`: String ko ek hi pass mein numbers, operators, `(` aur `)` mein todta hai. `needOpnd`, `prevLP`, `prevOp`, aur `depth` flags use karke empty `()`, unbalanced brackets, consecutive operators (`5 + * 3`), missing operands (`* 5 + 2`, `5 +`), aur invalid characters (`5 + a`) turant pakadta hai.
2. **`src/infix_postfix.cpp` (Approach 1 — 2 Passes):**
   - **Pass 1:** `opStack` ki help se infix tokens ko `postfix` vector mein convert karta hai (`>=` condition left-associativity maintain karti hai).
   - **Pass 2:** `postfix` vector ko scan karke `valStack` se calculate karta hai (pehle `rhs` pop hota hai, phir `lhs`, taaki `20 - 5` ulta `5 - 20` na ho!).
3. **`src/two_stack_direct.cpp` (Approach 2 — 1 Pass):**
   - Do stacks (`vals` aur `ops`) ek saath chalte hain. Koi `postfix` vector nahi banta.
   - Jab bhi `)` aaye ya lower/equal precedence operator aaye, `reduce()` function turant 1 operator + 2 values pop karke solve kar deta hai.

---

## 3. Top 10 Examiner Viva Questions & Crisp Answers

1. **Q: Why did you choose Stacks instead of Arrays or Queues?**  
   **A:** Parentheses and operator precedence follow **LIFO (Last-In, First-Out)** order: the innermost `(` opened most recently must close first, and higher-precedence operators (`*`, `/`) must execute before deferred `+`, `-`.

2. **Q: Why do you pop when `prec(top) >= prec(curOp)` instead of strictly `>`?**  
   **A:** Because `+`, `-`, `*`, `/` are **left-associative**. Using `>=` pops equal-precedence earlier operators first so `20 - 5 - 3` evaluates as `(20 - 5) - 3 = 12` instead of `20 - (5 - 3) = 18`. (For right-associative `^`, we would change `>=` to `>`.)

3. **Q: Why did you check `std::fabs(b) < 1e-12` instead of `b == 0.0`?**  
   **A:** In IEEE 754 `double`, `0.1 + 0.2 - 0.3` evaluates to `~5.55e-17` instead of exact `0.0`. Checking `< 1e-12` safely catches both exact zero (`10 / 0`, `10 / (5 - 2 - 3)`) and floating-point cancellation (`25 / (0.1 + 0.2 - 0.3)`).

4. **Q: Why does Approach 2 use 1,296× less auxiliary memory at $N=50{,}000$?**  
   **A:** Approach 1 must buffer the entire `postfix` vector (~39,521 tokens) before Phase 2 starts ($\Theta(n)$ space always). Approach 2 evaluates eagerly, so inside any unparenthesized frame at most 2 operators (`+` then `*`) and 3 values wait on the stacks — keeping total memory $O(\text{depth}) \approx 30.5$ elements!

5. **Q: When can Approach 2 also suffer poor performance or high memory?**  
   **A:** When an adversarial expression nests parentheses $O(n)$ levels deep (e.g., `((((...))))` with depth 2,000), eager reduction is blocked by `(` barriers, so Approach 2's stack depth also grows linearly to `2,003` elements ($O(n)$ worst-case space).

6. **Q: When would you still prefer Approach 1 (Infix-to-Postfix)?**  
   **A:** In formula engines, spreadsheets, or compilers where the same expression is parsed once into Postfix (RPN) and re-evaluated thousands of times with different variable values, or converted into bytecode/ASTs.

7. **Q: How is Implementation Complexity different between the two?**  
   **A:** Approach 2 is shorter (**56 lines** vs. **65 lines**), uses a single pass with one `reduce()` lambda, and catches both syntax and division-by-zero errors immediately on the fly, whereas Approach 1 requires maintaining two separate loops and an intermediate token vector.

8. **Q: Why did you pop `rhs` before `lhs` during subtraction/division?**  
   **A:** Stacks are LIFO. Since `lhs` is pushed first and `rhs` second, `stack.top()` holds `rhs`. Popping `rhs` first preserves `lhs - rhs` and `lhs / rhs`.

9. **Q: How would you extend the calculator to support unary minus (`-5 + 3`)?**  
   **A:** When `s[i] == '-'` and `needOpnd == true` (start of expression, after `(`, or after an operator), we can inject a `0` token before `-` or mark a unary `NEG` operator with precedence 3. (Our current grammar fixes strictly binary operators as an explicit assumption.)

10. **Q: What does the alternating loop (`it % 2`) in `main_benchmark.cpp` do?**  
    **A:** It alternates which algorithm runs first on each iteration so CPU cache warming doesn't unfairly bias one algorithm over the other across the 50 runs.
