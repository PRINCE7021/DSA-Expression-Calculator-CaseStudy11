# Complete Data Structures & Algorithms Master Study Guide (C++11)

| Metadata | Details |
| :--- | :--- |
| **Author** | **Prince Singh** ([@PRINCE7021](https://github.com/PRINCE7021)) |
| **Roll Number** | `150096725168` |
| **Program & Institution** | B.Tech CSE (2025–2029), School of Future Tech, ITM Skills University, Kharghar, Navi Mumbai |
| **Language Standard** | C++11 (`g++ -std=c++11 -O2`, STL + Custom Implementations) |
| **Parent Project** | [DSA-Expression-Calculator-CaseStudy11](https://github.com/PRINCE7021/DSA-Expression-Calculator-CaseStudy11) |

---

## Table of Contents

- [Module 1: Foundations & Asymptotic Analysis](#module-1-foundations--asymptotic-analysis)
- [Module 2: Arrays, Strings & Bit Manipulation](#module-2-arrays-strings--bit-manipulation)
- [Module 3: Recursion & Backtracking](#module-3-recursion--backtracking)
- [Module 4: Linked Lists (Pointer-Based Linear Structures)](#module-4-linked-lists-pointer-based-linear-structures)
- [Module 5: Stacks & Queues (Deep Dive + Expression Parsing)](#module-5-stacks--queues-deep-dive--expression-parsing)
- [Module 6: Searching & Sorting Algorithms](#module-6-searching--sorting-algorithms)
- [Module 7: Hashing & Hash Tables](#module-7-hashing--hash-tables)
- [Module 8: Trees & Binary Search Trees (BST)](#module-8-trees--binary-search-trees-bst)
- [Module 9: Graphs & Shortest Path Algorithms](#module-9-graphs--shortest-path-algorithms)
- [Module 10: Greedy Algorithms & Dynamic Programming (DP)](#module-10-greedy-algorithms--dynamic-programming-dp)
- [Module 11: Master Complexity Cheat Sheet & Interview Revision Checklist](#module-11-master-complexity-cheat-sheet--interview-revision-checklist)

---

## Module 1: Foundations & Asymptotic Analysis

Algorithmic analysis measures how runtime and memory scale as input size $n \to \infty$, independent of hardware clock speed or compiler quirks.

### 1.1 Asymptotic Notations ($O$, $\Omega$, $\Theta$)
- **Big-O ($O(g(n))$ — Asymptotic Upper Bound):** Worst-case guarantee. $f(n) = O(g(n))$ if there exist constants $c > 0, n_0 \ge 0$ such that $0 \le f(n) \le c \cdot g(n)$ for all $n \ge n_0$.
- **Big-Omega ($\Omega(g(n))$ — Asymptotic Lower Bound):** Minimum work required. $f(n) = \Omega(g(n))$ if $f(n) \ge c \cdot g(n)$ for all $n \ge n_0$.
- **Big-Theta ($\Theta(g(n))$ — Tight Bound):** Exact growth rate. $f(n) = \Theta(g(n))$ iff $f(n) = O(g(n))$ and $f(n) = \Omega(g(n))$.

### 1.2 Growth-Rate Hierarchy
From fastest to slowest as $n$ grows:
$$O(1) < O(\log n) < O(\sqrt{n}) < O(n) < O(n \log n) < O(n^2) < O(n^3) < O(2^n) < O(n!)$$

| Complexity | Typical Input Limit (1 sec $\approx 10^8$ ops) | Example Algorithm |
| :--- | :--- | :--- |
| $O(1)$ | Unlimited | Array index access, stack push/pop |
| $O(\log n)$ | $n \le 10^{18}$ | Binary Search, balanced BST lookup |
| $O(n)$ | $n \le 10^7$ | Linear scan, Kadane's algorithm, Shunting Yard |
| $O(n \log n)$ | $n \le 10^6$ | Merge Sort, Heap Sort, Dijkstra with heap |
| $O(n^2)$ | $n \le 5 \times 10^3$ | Bubble/Insertion Sort, naive DP pairs |
| $O(2^n)$ | $n \le 22$ | Subset generation, un-memoized recursion |
| $O(n!)$ | $n \le 11$ | Permutations, Traveling Salesman brute force |

### 1.3 Best, Average, Worst Case & Space Complexity
- **Worst Case:** Input causing maximum operations (e.g., Quick Sort with already-sorted array and bad pivot $\implies O(n^2)$).
- **Average Case:** Expected cost across random inputs (e.g., Quick Sort $\implies O(n \log n)$).
- **Best Case:** Minimum operations (e.g., Insertion Sort on sorted array $\implies O(n)$).
- **Auxiliary Space vs. Total Space:** *Auxiliary space* is extra temporary memory allocated by the algorithm (stacks, buffers, recursion frames), excluding the input array itself.

### 1.4 Recurrence Relations & Master Theorem
For divide-and-conquer recurrences $T(n) = a\,T(n/b) + f(n)$ where $a \ge 1, b > 1$, let $c_{\text{crit}} = \log_b a$:
1. **Leaf-heavy ($f(n) = O(n^{c_{\text{crit}} - \epsilon})$):** $T(n) = \Theta(n^{\log_b a})$. *(Example: Binary tree traversal $T(n) = 2T(n/2) + O(1) \implies \Theta(n)$)*
2. **Balanced ($f(n) = \Theta(n^{c_{\text{crit}}} \log^k n)$):** $T(n) = \Theta(n^{\log_b a} \log^{k+1} n)$. *(Example: Merge Sort $T(n) = 2T(n/2) + \Theta(n) \implies \Theta(n \log n)$)*
3. **Root-heavy ($f(n) = \Omega(n^{c_{\text{crit}} + \epsilon})$ + regularity):** $T(n) = \Theta(f(n))$. *(Example: Binary Search $T(n) = T(n/2) + O(1) \implies \Theta(\log n)$)*

```cpp
// Module 1: Demonstrating O(1), O(log n), O(n), and O(n^2) patterns in C++11
#include <iostream>
#include <vector>

int constantAccess(const std::vector<int>& a, std::size_t idx) {
    return a[idx]; // O(1) time, O(1) space
}

int logSteps(long long n) {
    int steps = 0;
    while (n > 1) {
        n /= 2;    // Input halves each iteration -> O(log n)
        ++steps;
    }
    return steps;
}

long long linearSum(const std::vector<int>& a) {
    long long total = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        total += a[i]; // O(n) time, O(1) auxiliary space
    }
    return total;
}

int main() {
    std::vector<int> nums = {4, 8, 15, 16, 23, 42};
    std::cout << "O(1) access: " << constantAccess(nums, 3) << "\n";
    std::cout << "O(log n) steps for 1024: " << logSteps(1024) << "\n";
    std::cout << "O(n) sum: " << linearSum(nums) << "\n";
    return 0;
}
```

---

## Module 2: Arrays, Strings & Bit Manipulation

### 2.1 Static vs. Dynamic Arrays (`std::vector`)
- **Static Array (`int arr[N]`):** Fixed compile-time size, contiguous stack/static memory, zero resizing overhead.
- **Dynamic Array (`std::vector<int>`):** Contiguous heap buffer that doubles capacity (`capacity *= 2`) when full. Insertion at the back (`push_back`) is **$O(1)$ amortized** across $n$ pushes (total copy work $\le 2n$).

```text
Contiguous Memory Layout (sizeof(int) = 4 bytes):
Address:  0x100   0x104   0x108   0x10C
        +-------+-------+-------+-------+
Value:  |  10   |  20   |  30   |  40   |
        +-------+-------+-------+-------+
Index:      0       1       2       3
Address(arr[i]) = base_address + i * sizeof(element)  -> O(1) random access!
```

### 2.2 Essential Array Techniques: Prefix Sums, Sliding Window & Two Pointers
- **Prefix Sums:** Precompute `pref[i+1] = pref[i] + a[i]` in $O(n)$ to answer any subarray sum `[l, r]` in **$O(1)$**: `pref[r+1] - pref[l]`.
- **Two Pointers:** Converging indices (`left = 0, right = n - 1`) on sorted arrays or palindromes eliminate nested $O(n^2)$ loops.
- **Sliding Window:** Maintain an active range `[l, r]` where `r` expands and `l` shrinks monotonically ($O(n)$ total operations).

```cpp
// Module 2A: Prefix Sum, Two-Pointer Pair Sum (sorted), & Sliding Window Max Sum of Size k
#include <algorithm>
#include <iostream>
#include <vector>

int rangeSum(const std::vector<int>& pref, int l, int r) {
    return pref[r + 1] - pref[l]; // O(1) query
}

bool hasPairWithSum(const std::vector<int>& sortedArr, int target) {
    int l = 0, r = static_cast<int>(sortedArr.size()) - 1;
    while (l < r) {
        int s = sortedArr[l] + sortedArr[r];
        if (s == target) return true;
        if (s < target) ++l;
        else --r;
    }
    return false;
}

int maxWindowSum(const std::vector<int>& a, int k) {
    int cur = 0;
    for (int i = 0; i < k; ++i) cur += a[i];
    int best = cur;
    for (std::size_t i = k; i < a.size(); ++i) {
        cur += a[i] - a[i - k]; // Slide window by adding right, removing left
        best = std::max(best, cur);
    }
    return best;
}

int main() {
    std::vector<int> a = {2, 5, 7, 1, 9, 3};
    std::vector<int> pref(a.size() + 1, 0);
    for (std::size_t i = 0; i < a.size(); ++i) pref[i + 1] = pref[i] + a[i];

    std::cout << "Sum[1..4]: " << rangeSum(pref, 1, 4) << "\n";
    std::cout << "Max window(k=3): " << maxWindowSum(a, 3) << "\n";
    std::vector<int> s = {1, 3, 4, 7, 11};
    std::cout << "Pair sum 10 exists: " << (hasPairWithSum(s, 10) ? "Yes" : "No") << "\n";
    return 0;
}
```

### 2.3 Strings & KMP Pattern Matching Overview
- **`std::string`:** Mutable contiguous character sequence in C++11 with $O(1)$ amortized `push_back` and $O(1)$ `size()`.
- **KMP (Knuth-Morris-Pratt) Algorithm:** Avoids re-scanning matched characters by precomputing the **LPS (Longest Proper Prefix which is also Suffix)** array of pattern $P$ in $O(m)$, achieving **$O(n + m)$** worst-case substring search vs. $O(n \cdot m)$ naive matching.

```cpp
// Module 2B: Palindrome check, Anagram check, & KMP Substring Search in C++11
#include <iostream>
#include <string>
#include <vector>

bool isPalindrome(const std::string& s) {
    int l = 0, r = static_cast<int>(s.size()) - 1;
    while (l < r) {
        if (s[l++] != s[r--]) return false;
    }
    return true;
}

bool areAnagrams(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    int freq[256] = {0};
    for (std::size_t i = 0; i < a.size(); ++i) {
        ++freq[static_cast<unsigned char>(a[i])];
        --freq[static_cast<unsigned char>(b[i])];
    }
    for (int c : freq) if (c != 0) return false;
    return true;
}

int kmpSearch(const std::string& text, const std::string& pat) {
    if (pat.empty()) return 0;
    std::vector<int> lps(pat.size(), 0);
    for (std::size_t i = 1, len = 0; i < pat.size();) {
        if (pat[i] == pat[len]) {
            lps[i++] = static_cast<int>(++len);
        } else if (len != 0) {
            len = static_cast<std::size_t>(lps[len - 1]);
        } else {
            lps[i++] = 0;
        }
    }
    for (std::size_t i = 0, j = 0; i < text.size();) {
        if (text[i] == pat[j]) { ++i; ++j; }
        if (j == pat.size()) return static_cast<int>(i - j);
        if (i < text.size() && text[i] != pat[j]) {
            if (j != 0) j = static_cast<std::size_t>(lps[j - 1]);
            else ++i;
        }
    }
    return -1;
}

int main() {
    std::cout << "racecar pal: " << isPalindrome("racecar") << "\n";
    std::cout << "listen/silent anagram: " << areAnagrams("listen", "silent") << "\n";
    std::cout << "KMP index: " << kmpSearch("ababcabcabababd", "ababd") << "\n";
    return 0;
}
```

### 2.4 Bit Manipulation Essentials
Bitwise operators manipulate binary representations in single CPU cycles ($O(1)$):
- `&` (AND), `|` (OR), `^` (XOR: $x \oplus x = 0, x \oplus 0 = x$), `~` (NOT), `<<` (left shift $\times 2^k$), `>>` (right shift $\div 2^k$).

| Trick | Expression | Why It Works |
| :--- | :--- | :--- |
| Check $k$-th bit | `(n >> k) & 1` | Shifts target bit to LSB and masks |
| Set $k$-th bit | `n \| (1 << k)` | Forces bit $k$ to `1` |
| Clear $k$-th bit | `n & ~(1 << k)` | Forces bit $k$ to `0` |
| Toggle $k$-th bit | `n ^ (1 << k)` | Flips bit $k$ |
| Power of 2 check | `n > 0 && (n & (n - 1)) == 0` | Power of 2 has exactly one set bit |
| Clear lowest set bit | `n & (n - 1)` | Brian Kernighan's set-bit counting trick |

```cpp
// Module 2C: Bit manipulation idioms & XOR Single-Number Finder
#include <iostream>
#include <vector>

bool isPowerOfTwo(int n) { return n > 0 && (n & (n - 1)) == 0; }
int setBit(int n, int k) { return n | (1 << k); }
int clearBit(int n, int k) { return n & ~(1 << k); }

int singleNumber(const std::vector<int>& nums) {
    int ans = 0;
    for (int x : nums) ans ^= x; // Duplicate pairs cancel: a ^ a = 0
    return ans;
}

int main() {
    std::cout << "16 is pow2: " << isPowerOfTwo(16) << "\n";
    std::cout << "Set bit 2 of 8: " << setBit(8, 2) << "\n";
    std::cout << "Clear bit 3 of 12: " << clearBit(12, 3) << "\n";
    std::vector<int> arr = {4, 1, 2, 1, 2};
    std::cout << "Unique element: " << singleNumber(arr) << "\n";
    return 0;
}
```

---

## Module 3: Recursion & Backtracking

### 3.1 Call Stack Visualization & Tail Recursion
Every recursive call pushes a **stack frame** (parameters, local variables, return address) onto the program's **Call Stack**. Missing or unreachable base cases trigger **Stack Overflow**.
- **Base Case:** Terminating condition that stops recursion.
- **Recursive Case:** Reduces the problem strictly toward the base case.
- **Tail Recursion:** Recursive call is the *very last* operation in the function (`return helper(n - 1, n * acc);`), allowing `-O2` compilers to reuse the same stack frame ($O(1)$ stack space).

```text
Call Stack for factorial(3):
  [ factorial(1) -> returns 1 ]    <-- Top (Base Case)
  [ factorial(2) -> waits 2 * 1 ]
  [ factorial(3) -> waits 3 * 2 ]
  [ main()       -> waits 6     ]  <-- Bottom
```

### 3.2 Classic Recursion & Backtracking Patterns
**Backtracking** explores a decision tree by choosing an option, recursing, and **undoing ("backtracking")** the choice upon returning:
1. **Subsets (Power Set):** Include vs. exclude each element $\implies 2^n$ subsets ($O(n \cdot 2^n)$).
2. **Permutations:** Swap current position `idx` with every `i >= idx`, recurse, then swap back ($O(n \cdot n!)$).
3. **N-Queens & Rat in a Maze:** Prune invalid branches early whenever a row/diagonal conflict or blocked cell appears.

```cpp
// Module 3: Memoized Fibonacci, Tower of Hanoi, Subsets, Permutations, & N-Queens Count
#include <iostream>
#include <vector>

long long fibMemo(int n, std::vector<long long>& dp) {
    if (n <= 1) return n;
    if (dp[n] != -1) return dp[n];
    return dp[n] = fibMemo(n - 1, dp) + fibMemo(n - 2, dp); // O(n) time, O(n) space
}

void towerOfHanoi(int n, char src, char aux, char dst) {
    if (n == 0) return;
    towerOfHanoi(n - 1, src, dst, aux);
    std::cout << "Move disk " << n << " from " << src << " -> " << dst << "\n";
    towerOfHanoi(n - 1, aux, src, dst); // Total moves: 2^n - 1
}

void genSubsets(int idx, const std::vector<int>& nums, std::vector<int>& cur,
                std::vector<std::vector<int>>& out) {
    if (idx == static_cast<int>(nums.size())) {
        out.push_back(cur);
        return;
    }
    genSubsets(idx + 1, nums, cur, out);        // Exclude nums[idx]
    cur.push_back(nums[idx]);
    genSubsets(idx + 1, nums, cur, out);        // Include nums[idx]
    cur.pop_back();                             // Backtrack
}

void solveNQueens(int row, int n, std::vector<int>& cols, std::vector<int>& d1,
                  std::vector<int>& d2, int& count) {
    if (row == n) { ++count; return; }
    for (int c = 0; c < n; ++c) {
        if (cols[c] || d1[row - c + n] || d2[row + c]) continue;
        cols[c] = d1[row - c + n] = d2[row + c] = 1;
        solveNQueens(row + 1, n, cols, d1, d2, count);
        cols[c] = d1[row - c + n] = d2[row + c] = 0; // Undo choice
    }
}

int main() {
    std::vector<long long> dp(11, -1);
    std::cout << "Fib(10): " << fibMemo(10, dp) << "\n";
    towerOfHanoi(2, 'A', 'B', 'C');

    std::vector<int> cur;
    std::vector<std::vector<int>> subs;
    genSubsets(0, {1, 2, 3}, cur, subs);
    std::cout << "Subsets of {1,2,3}: " << subs.size() << "\n";

    int n = 4, solutions = 0;
    std::vector<int> cols(n, 0), d1(2 * n + 1, 0), d2(2 * n + 1, 0);
    solveNQueens(0, n, cols, d1, d2, solutions);
    std::cout << "4-Queens solutions: " << solutions << "\n";
    return 0;
}
```

---

## Module 4: Linked Lists (Pointer-Based Linear Structures)

Unlike arrays, linked lists allocate nodes non-contiguously on the heap and connect them via pointers—enabling **$O(1)$ insertion/deletion** given a node reference, at the cost of **$O(n)$ random access** and extra pointer memory.

### 4.1 Singly Linked List & Pointer Mechanics
```text
Head Insertion (node X):
  X->next = head;  head = X;

   head
    |
    v
  +---+----+     +----+----+     +----+------+
  | X | *--+---> | 10 | *--+---> | 20 | NULL |
  +---+----+     +----+----+     +----+------+

Iterative Reversal (prev, curr, nxt):
  NULL <- [10]    [20] -> [30] -> NULL
           ^       ^       ^
          prev    curr    nxt
```

### 4.2 Floyd's Cycle Detection (Tortoise & Hare)
Maintain `slow` (moves 1 step) and `fast` (moves 2 steps). If a cycle exists, `fast` laps `slow` inside the loop in $O(n)$ time and $O(1)$ space.

```cpp
// Module 4: Singly Linked List (Insert, Delete, Reverse, Floyd Cycle) + Doubly Linked List
#include <iostream>

struct Node {
    int val;
    Node* next;
    explicit Node(int v) : val(v), next(nullptr) {}
};

void pushFront(Node*& head, int val) {
    Node* n = new Node(val);
    n->next = head;
    head = n;
}

void pushBack(Node*& head, int val) {
    Node* n = new Node(val);
    if (!head) { head = n; return; }
    Node* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = n;
}

void deleteByValue(Node*& head, int key) {
    if (!head) return;
    if (head->val == key) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
        return;
    }
    Node* cur = head;
    while (cur->next && cur->next->val != key) cur = cur->next;
    if (cur->next) {
        Node* target = cur->next;
        cur->next = target->next;
        delete target;
    }
}

Node* reverseIterative(Node* head) {
    Node* prev = nullptr;
    Node* curr = head;
    while (curr) {
        Node* nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    return prev;
}

Node* reverseRecursive(Node* head) {
    if (!head || !head->next) return head;
    Node* newHead = reverseRecursive(head->next);
    head->next->next = head;
    head->next = nullptr;
    return newHead;
}

bool hasCycle(Node* head) {
    Node* slow = head;
    Node* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

// Doubly Linked List Node
struct DNode {
    int val;
    DNode* prev;
    DNode* next;
    explicit DNode(int v) : val(v), prev(nullptr), next(nullptr) {}
};

int main() {
    Node* head = nullptr;
    pushBack(head, 10);
    pushBack(head, 20);
    pushFront(head, 5);
    deleteByValue(head, 20);
    head = reverseIterative(head); // 10 -> 5
    std::cout << "Reversed head: " << head->val << ", Cycle: " << hasCycle(head) << "\n";
    return 0;
}
```

### 4.3 Doubly & Circular Linked Lists vs. Arrays
- **Doubly Linked List:** Each node stores `prev` and `next`, allowing $O(1)$ deletion of *any* known node (used in **LRU Cache** + hash map) and bidirectional traversal.
- **Circular Linked List:** Tail's `next` points back to `head` (no `nullptr` end), useful in round-robin CPU scheduling.

---

## Module 5: Stacks & Queues (Deep Dive + Expression Parsing)

*(This module connects directly to **Case Study No. 11: Expression Calculator** in `src/`.)*

### 5.1 Stack (LIFO): Custom Array/Linked-List Implementation & `std::stack`
```text
Array Stack (topIdx = 2):  [ 10 | 20 | 30 | __ | __ ]   push: arr[++topIdx] = x
                                        ^ topIdx         pop : return arr[topIdx--]
```

### 5.2 Expression Parsing & Evaluation (Core Case Study Concepts)
1. **Infix → Postfix (Shunting Yard):** Numbers go straight to output; operators wait on `opStack` and pop whenever `prec(opStack.top()) >= prec(curOp)` (assuming left-associativity). `(` acts as a barrier; `)` pops until `(`.
2. **Postfix Evaluation:** Push numbers; on operator, pop `rhs`, then `lhs`, compute `lhs op rhs`, push result.
3. **Dijkstra's Two-Stack Direct Evaluator:** Maintains `values` (`double`) and `operators` (`char`) stacks in a single pass, executing reductions eagerly (`ReduceTop()`) instead of buffering a postfix vector—reducing bounded-nesting auxiliary space from $\Theta(n)$ to $O(\text{depth})$.
4. **Monotonic Stack (Next Greater Element):** Maintain a strictly decreasing stack of indices/values; whenever `a[i] > st.top()`, `a[i]` is the next greater element for `st.top()` ($O(n)$ total).

```cpp
// Module 5A: Custom ArrayStack, Monotonic Stack (Next Greater Element), & Two-Stack Evaluator
#include <iostream>
#include <stack>
#include <string>
#include <vector>

class ArrayStack {
    std::vector<int> data;
public:
    void push(int x) { data.push_back(x); }
    void pop() { if (!data.empty()) data.pop_back(); }
    int top() const { return data.back(); }
    bool empty() const { return data.empty(); }
};

std::vector<int> nextGreaterElements(const std::vector<int>& a) {
    std::vector<int> res(a.size(), -1);
    std::stack<int> st; // Monotonic decreasing stack of indices
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
        while (!st.empty() && a[i] > a[st.top()]) {
            res[st.top()] = a[i];
            st.pop();
        }
        st.push(i);
    }
    return res;
}

bool isBalancedBrackets(const std::string& s) {
    std::stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push(c);
        else if (c == ')' || c == ']' || c == '}') {
            if (st.empty()) return false;
            char t = st.top(); st.pop();
            if ((c == ')' && t != '(') || (c == ']' && t != '[') || (c == '}' && t != '{'))
                return false;
        }
    }
    return st.empty();
}

int main() {
    std::vector<int> nge = nextGreaterElements({4, 5, 2, 10, 8});
    std::cout << "NGE of {4,5,2,10,8}: ";
    for (int x : nge) std::cout << x << " ";
    std::cout << "\nBalanced {[()]}: " << isBalancedBrackets("{[()]}") << "\n";
    return 0;
}
```

### 5.3 Queue (FIFO), Circular Queue, Deque & Priority Queue
```text
Circular Queue (capacity = 5):
  front = (front + 1) % cap;   rear = (rear + 1) % cap;
  [ _ | 20 | 30 | 40 | _ ]
        ^front    ^rear
```
- **Linear Queue (`std::queue`):** $O(1)$ `push` at rear, $O(1)$ `pop` at front.
- **Circular Queue:** Wraps indices modulo capacity to reuse freed slots without shifting elements.
- **Deque (`std::deque`):** Double-ended queue supporting $O(1)$ `push_front`, `push_back`, `pop_front`, `pop_back` (essential for $O(n)$ Sliding Window Maximum).
- **Priority Queue (`std::priority_queue`):** Binary Heap adapter returning the largest (or smallest with `std::greater<int>`) element in $O(1)$ `top()` and $O(\log n)$ `push`/`pop`.

```cpp
// Module 5B: Circular Queue & STL Deque / Priority Queue in C++11
#include <deque>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

class CircularQueue {
    std::vector<int> buf;
    int head, tail, count, cap;
public:
    explicit CircularQueue(int k) : buf(k, 0), head(0), tail(0), count(0), cap(k) {}
    bool enqueue(int val) {
        if (count == cap) return false;
        buf[tail] = val;
        tail = (tail + 1) % cap;
        ++count;
        return true;
    }
    bool dequeue() {
        if (count == 0) return false;
        head = (head + 1) % cap;
        --count;
        return true;
    }
    int front() const { return count == 0 ? -1 : buf[head]; }
};

int main() {
    CircularQueue cq(3);
    cq.enqueue(10); cq.enqueue(20); cq.dequeue(); cq.enqueue(30);
    std::cout << "CQ front: " << cq.front() << "\n";

    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;
    minHeap.push(30); minHeap.push(10); minHeap.push(20);
    std::cout << "Min-Heap top: " << minHeap.top() << "\n";
    return 0;
}
```

---

## Module 6: Searching & Sorting Algorithms

### 6.1 Searching: Linear, Binary Search & Binary Search on Answer
- **Linear Search:** Scans sequentially in $O(n)$ time; works on unsorted data.
- **Binary Search:** Requires monotonic order; halves search space `[lo, hi]` each step in **$O(\log n)$**. Always compute `mid = lo + (hi - lo) / 2` to prevent integer overflow.
- **Binary Search on Answer:** Whenever feasibility `can(mid)` is monotonic (`false, false, ..., true, true`), binary search directly over the answer range `[minAns, maxAns]`.

```cpp
// Module 6A: Iterative & Recursive Binary Search + Binary Search on Answer
#include <iostream>
#include <vector>

int binarySearchIter(const std::vector<int>& a, int target) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

int binarySearchRec(const std::vector<int>& a, int lo, int hi, int target) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == target) return mid;
    if (a[mid] < target) return binarySearchRec(a, mid + 1, hi, target);
    return binarySearchRec(a, lo, mid - 1, target);
}

// Binary Search on Answer: integer floor(sqrt(x))
long long integerSqrt(long long x) {
    long long lo = 0, hi = x, ans = 0;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (mid <= 0 || mid <= x / mid) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}

int main() {
    std::vector<int> a = {2, 5, 8, 12, 16, 23, 38};
    std::cout << "Idx(16) iter: " << binarySearchIter(a, 16) << "\n";
    std::cout << "Idx(23) rec: " << binarySearchRec(a, 0, static_cast<int>(a.size()) - 1, 23) << "\n";
    std::cout << "floor(sqrt(50)): " << integerSqrt(50) << "\n";
    return 0;
}
```

### 6.2 Sorting Algorithms (C++11 Implementations & Properties)
- **Stable Sort:** Preserves the relative order of equal-valued elements (e.g., Merge Sort, Insertion Sort, Counting Sort).
- **In-Place Sort:** Uses $O(1)$ or $O(\log n)$ auxiliary stack space without copying the full array (e.g., Quick Sort, Heap Sort, Insertion Sort).

```cpp
// Module 6B: Bubble, Selection, Insertion, Merge, Quick (Lomuto), Heap, & Counting Sort
#include <algorithm>
#include <iostream>
#include <vector>

void bubbleSort(std::vector<int>& a) {
    for (std::size_t i = 0; i < a.size(); ++i) {
        bool swapped = false;
        for (std::size_t j = 0; j + 1 < a.size() - i; ++j) {
            if (a[j] > a[j + 1]) { std::swap(a[j], a[j + 1]); swapped = true; }
        }
        if (!swapped) break; // O(n) best case on already sorted array
    }
}

void selectionSort(std::vector<int>& a) {
    for (std::size_t i = 0; i + 1 < a.size(); ++i) {
        std::size_t minIdx = i;
        for (std::size_t j = i + 1; j < a.size(); ++j) {
            if (a[j] < a[minIdx]) minIdx = j;
        }
        std::swap(a[i], a[minIdx]); // Unstable, O(n^2) all cases
    }
}

void insertionSort(std::vector<int>& a) {
    for (std::size_t i = 1; i < a.size(); ++i) {
        int key = a[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key; // Stable, in-place, fast on nearly-sorted data
    }
}

void mergeSort(std::vector<int>& a, int l, int r) {
    if (l >= r) return;
    int mid = l + (r - l) / 2;
    mergeSort(a, l, mid);
    mergeSort(a, mid + 1, r);
    std::vector<int> tmp;
    tmp.reserve(r - l + 1);
    int i = l, j = mid + 1;
    while (i <= mid && j <= r) tmp.push_back(a[i] <= a[j] ? a[i++] : a[j++]);
    while (i <= mid) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = 0; k < static_cast<int>(tmp.size()); ++k) a[l + k] = tmp[k];
}

int lomutoPartition(std::vector<int>& a, int l, int r) {
    int pivot = a[r];
    int i = l;
    for (int j = l; j < r; ++j) {
        if (a[j] <= pivot) std::swap(a[i++], a[j]);
    }
    std::swap(a[i], a[r]);
    return i;
}

void quickSort(std::vector<int>& a, int l, int r) {
    if (l >= r) return;
    int p = lomutoPartition(a, l, r);
    quickSort(a, l, p - 1);
    quickSort(a, p + 1, r);
}

void siftDown(std::vector<int>& a, int n, int i) {
    while (true) {
        int largest = i, left = 2 * i + 1, right = 2 * i + 2;
        if (left < n && a[left] > a[largest]) largest = left;
        if (right < n && a[right] > a[largest]) largest = right;
        if (largest == i) break;
        std::swap(a[i], a[largest]);
        i = largest;
    }
}

void heapSort(std::vector<int>& a) {
    int n = static_cast<int>(a.size());
    for (int i = n / 2 - 1; i >= 0; --i) siftDown(a, n, i); // Build heap O(n)
    for (int i = n - 1; i > 0; --i) {
        std::swap(a[0], a[i]);
        siftDown(a, i, 0);
    }
}

void countingSort(std::vector<int>& a, int maxVal) {
    std::vector<int> cnt(maxVal + 1, 0);
    for (int x : a) ++cnt[x];
    int idx = 0;
    for (int v = 0; v <= maxVal; ++v) {
        while (cnt[v]-- > 0) a[idx++] = v; // O(n + k) non-comparison sort
    }
}

int main() {
    std::vector<int> a = {5, 1, 4, 2, 8, 0, 2};
    mergeSort(a, 0, static_cast<int>(a.size()) - 1);
    for (int x : a) std::cout << x << " ";
    std::cout << "\n";
    return 0;
}
```

---

## Module 7: Hashing & Hash Tables

A **Hash Table** maps arbitrary keys to array buckets using a hash function $h(\text{key}) \bmod M$, delivering **$O(1)$ average-case** lookup, insertion, and deletion ($O(n)$ worst case if all keys collide).

### 7.1 Collision Resolution Strategies
```text
Separate Chaining:                 Open Addressing (Linear Probing):
  [0] -> NULL                        [0] : (key=14)
  [1] -> [11] -> [21] -> NULL        [1] : (key=21)  <- collided at 0, probed +1
  [2] -> [12] -> NULL                [2] : EMPTY
```
- **Load Factor ($\alpha = n / M$):** Ratio of stored elements to table buckets. Rehashing (doubling $M$) when $\alpha > 0.75$ preserves $O(1)$ expected operations.
- **C++11 STL Containers:** `std::unordered_map<K, V>` and `std::unordered_set<K>` use separate chaining (whereas `std::map`/`std::set` use Red-Black Trees in $O(\log n)$).

```cpp
// Module 7: Custom Separate-Chaining Hash Map & STL Frequency-Counting Two-Sum
#include <iostream>
#include <list>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class ChainedHashMap {
    std::vector<std::list<std::pair<int, int>>> buckets;
    std::size_t hashKey(int k) const {
        return static_cast<std::size_t>(k < 0 ? -k : k) % buckets.size();
    }
public:
    explicit ChainedHashMap(std::size_t cap = 16) : buckets(cap) {}
    void put(int k, int v) {
        auto& lst = buckets[hashKey(k)];
        for (auto& kv : lst) {
            if (kv.first == k) { kv.second = v; return; }
        }
        lst.push_back({k, v});
    }
    bool get(int k, int& out) const {
        const auto& lst = buckets[hashKey(k)];
        for (const auto& kv : lst) {
            if (kv.first == k) { out = kv.second; return true; }
        }
        return false;
    }
};

std::pair<int, int> twoSum(const std::vector<int>& nums, int target) {
    std::unordered_map<int, int> seen; // value -> index in O(n) average time
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        int need = target - nums[i];
        auto it = seen.find(need);
        if (it != seen.end()) return {it->second, i};
        seen[nums[i]] = i;
    }
    return {-1, -1};
}

int main() {
    ChainedHashMap mp;
    mp.put(42, 999);
    int v = 0;
    if (mp.get(42, v)) std::cout << "Custom Hash[42] = " << v << "\n";
    auto p = twoSum({2, 7, 11, 15}, 9);
    std::cout << "Two-Sum indices: " << p.first << ", " << p.second << "\n";
    return 0;
}
```

---

## Module 8: Trees & Binary Search Trees (BST)

### 8.1 Binary Tree Terminology & Traversals
```text
           10          <-- Root (depth = 0, height = 2)
         /    \
        5      15      <-- Internal nodes
       / \       \
      2   7       20   <-- Leaves (no children)

DFS Traversals:
  Preorder  (Root, L, R): 10, 5, 2, 7, 15, 20
  Inorder   (L, Root, R): 2, 5, 7, 10, 15, 20  (Sorted order in a BST!)
  Postorder (L, R, Root): 2, 7, 5, 20, 15, 10
BFS Traversal (Level-Order): 10 | 5, 15 | 2, 7, 20
```

- **Balanced Tree:** Height $h = O(\log n)$ (e.g., AVL / Red-Black Tree).
- **Skewed Tree:** Every node has 1 child $\implies$ degenerates into a linked list with $h = O(n)$.

```cpp
// Module 8A: Recursive & Iterative DFS Traversals + Level-Order BFS
#include <iostream>
#include <queue>
#include <stack>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

void inorderRecursive(TreeNode* root) {
    if (!root) return;
    inorderRecursive(root->left);
    std::cout << root->val << " ";
    inorderRecursive(root->right);
}

void inorderIterative(TreeNode* root) {
    std::stack<TreeNode*> st;
    TreeNode* cur = root;
    while (cur || !st.empty()) {
        while (cur) { st.push(cur); cur = cur->left; }
        cur = st.top(); st.pop();
        std::cout << cur->val << " ";
        cur = cur->right;
    }
}

void levelOrderBFS(TreeNode* root) {
    if (!root) return;
    std::queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front(); q.pop();
        std::cout << cur->val << " ";
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
}
```

### 8.2 Binary Search Tree (BST): Search, Insert, Delete, LCA & Validation
In a valid **BST**, for every node $x$, all keys in `x->left` are strictly $< x.\text{val}$ and all keys in `x->right` are strictly $> x.\text{val}$.
- **Deletion Cases:**
  1. **0 children (Leaf):** Delete node and return `nullptr`.
  2. **1 child:** Replace node with its non-null child.
  3. **2 children:** Copy the **inorder successor** (minimum node in `right` subtree), then recursively delete that successor from `right`.

```cpp
// Module 8B: BST Operations (Search, Insert, Delete, Validate, LCA)
#include <climits>
#include <iostream>

struct BSTNode {
    int val;
    BSTNode* left;
    BSTNode* right;
    explicit BSTNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

BSTNode* bstInsert(BSTNode* root, int key) {
    if (!root) return new BSTNode(key);
    if (key < root->val) root->left = bstInsert(root->left, key);
    else if (key > root->val) root->right = bstInsert(root->right, key);
    return root;
}

BSTNode* bstMin(BSTNode* root) {
    while (root && root->left) root = root->left;
    return root;
}

BSTNode* bstDelete(BSTNode* root, int key) {
    if (!root) return nullptr;
    if (key < root->val) root->left = bstDelete(root->left, key);
    else if (key > root->val) root->right = bstDelete(root->right, key);
    else {
        if (!root->left) { BSTNode* r = root->right; delete root; return r; }
        if (!root->right) { BSTNode* l = root->left; delete root; return l; }
        BSTNode* succ = bstMin(root->right);
        root->val = succ->val;
        root->right = bstDelete(root->right, succ->val);
    }
    return root;
}

bool isValidBST(BSTNode* root, long long minV = LLONG_MIN, long long maxV = LLONG_MAX) {
    if (!root) return true;
    if (root->val <= minV || root->val >= maxV) return false;
    return isValidBST(root->left, minV, root->val) &&
           isValidBST(root->right, root->val, maxV);
}

BSTNode* bstLCA(BSTNode* root, int p, int q) {
    while (root) {
        if (p < root->val && q < root->val) root = root->left;
        else if (p > root->val && q > root->val) root = root->right;
        else return root; // Split point is Lowest Common Ancestor
    }
    return nullptr;
}
```

### 8.3 Self-Balancing Trees (AVL Rotations) & Binary Heaps
- **AVL Tree:** Enforces $|\text{height}(L) - \text{height}(R)| \le 1$ at every node using $O(1)$ rotations:
  - **LL Case:** Single Right Rotation (`rightRotate(z)`).
  - **RR Case:** Single Left Rotation (`leftRotate(z)`).
  - **LR Case:** Left-rotate left child, then Right-rotate `z`.
  - **RL Case:** Right-rotate right child, then Left-rotate `z`.
- **Binary Heap (Array-Backed Complete Tree):** For index $i$: `parent = (i - 1) / 2`, `left = 2i + 1`, `right = 2i + 2`. Insert sifts up in $O(\log n)$; Extract-Min/Max swaps root with last element and `heapify` sifts down in $O(\log n)$.

---

## Module 9: Graphs & Shortest Path Algorithms

### 9.1 Graph Representations
```text
Graph: 0 -- 1 -- 2        Adjacency List (O(V + E) space):
        \   |               0: [1, 2]
         \  |               1: [0, 2]
            2 (triangle)    2: [0, 1]
```
- **Adjacency Matrix (`V x V`):** $O(1)$ edge existence check, $O(V^2)$ space (best for dense graphs).
- **Adjacency List (`vector<vector<int>>`):** $O(V + E)$ space (best for sparse real-world graphs).

### 9.2 Traversals (BFS & DFS), Cycle Detection & Topological Sort
- **BFS (Queue):** Explores level by level; finds **shortest unweighted path** in $O(V + E)$.
- **DFS (Recursion / Stack):** Explores depth-first; powers cycle detection, connected components, and topological ordering.
- **Cycle Detection:**
  - *Undirected:* Neighbor `v` is already visited and `v != parent`.
  - *Directed:* Neighbor `v` is currently in the active recursion stack (`state[v] == 1`).
- **Topological Sort (DAG only):** Kahn's BFS algorithm repeatedly pops 0-indegree vertices and decrements neighbor indegrees ($O(V + E)$).

```cpp
// Module 9A: BFS, DFS, Cycle Detection (Directed), & Kahn's Topological Sort
#include <iostream>
#include <queue>
#include <vector>

void bfs(int start, const std::vector<std::vector<int>>& adj) {
    std::vector<bool> vis(adj.size(), false);
    std::queue<int> q;
    vis[start] = true;
    q.push(start);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        std::cout << u << " ";
        for (int v : adj[u]) {
            if (!vis[v]) { vis[v] = true; q.push(v); }
        }
    }
}

bool hasDirectedCycleDFS(int u, const std::vector<std::vector<int>>& adj,
                         std::vector<int>& state) {
    state[u] = 1; // 0 = unvisited, 1 = visiting (on stack), 2 = done
    for (int v : adj[u]) {
        if (state[v] == 1) return true;
        if (state[v] == 0 && hasDirectedCycleDFS(v, adj, state)) return true;
    }
    state[u] = 2;
    return false;
}

std::vector<int> kahnTopoSort(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<int> indeg(n, 0), order;
    for (int u = 0; u < n; ++u)
        for (int v : adj[u]) ++indeg[v];
    std::queue<int> q;
    for (int i = 0; i < n; ++i) if (indeg[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    return order; // If order.size() < n, graph contains a cycle!
}
```

### 9.3 Shortest Paths (Dijkstra, Bellman-Ford) & MST (Kruskal + DSU, Prim)
- **Dijkstra's Algorithm ($O((V + E)\log V)$):** Greedy min-heap expansion for **non-negative edge weights**.
- **Bellman-Ford ($O(V \cdot E)$):** Relaxes all edges $V - 1$ times; supports **negative edge weights** and detects negative cycles on the $V$-th pass.
- **Disjoint Set Union (DSU) & Kruskal's MST ($O(E \log E)$):** Sorts edges by weight and merges components via Union-Find with **path compression** and **union by rank** ($\approx O(\alpha(V))$ amortized).
- **Prim's MST ($O((V + E)\log V)$):** Grows MST from a start vertex using a min-heap of `(edge_weight, vertex)`.

```cpp
// Module 9B: Dijkstra's Shortest Path & DSU + Kruskal's MST in C++11
#include <algorithm>
#include <climits>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

std::vector<int> dijkstra(int n, int src,
                          const std::vector<std::vector<std::pair<int, int>>>& adj) {
    std::vector<int> dist(n, INT_MAX);
    typedef std::pair<int, int> P; // (distance, vertex)
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        P top = pq.top(); pq.pop();
        int d = top.first, u = top.second;
        if (d > dist[u]) continue; // Skip stale entry
        for (const auto& edge : adj[u]) {
            int v = edge.first, w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

class DSU {
    std::vector<int> parent, rankVec;
public:
    explicit DSU(int n) : parent(n), rankVec(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int x) {
        return parent[x] == x ? x : (parent[x] = find(parent[x])); // Path compression
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rankVec[a] < rankVec[b]) std::swap(a, b);
        parent[b] = a;
        if (rankVec[a] == rankVec[b]) ++rankVec[a];
        return true;
    }
};

struct Edge { int u, v, w; };

int kruskalMST(int n, std::vector<Edge>& edges) {
    std::sort(edges.begin(), edges.end(),
              [](const Edge& a, const Edge& b) { return a.w < b.w; });
    DSU dsu(n);
    int mstWeight = 0;
    for (const auto& e : edges) {
        if (dsu.unite(e.u, e.v)) mstWeight += e.w;
    }
    return mstWeight;
}
```

---

## Module 10: Greedy Algorithms & Dynamic Programming (DP)

### 10.1 Greedy Strategy
Makes the locally optimal choice at each step without backtracking—valid only when the problem satisfies the **Greedy Choice Property** and **Optimal Substructure**:
- **Activity Selection:** Sort intervals by **earliest finish time**; pick next non-overlapping activity ($O(n \log n)$).
- **Fractional Knapsack:** Sort items by **value/weight ratio** descending; take fractions when capacity runs low ($O(n \log n)$).
- **Huffman Coding:** Repeatedly merge the two lowest-frequency nodes via a Min-Heap to generate optimal prefix-free binary codes ($O(n \log n)$).

### 10.2 Dynamic Programming (DP): Memoization vs. Tabulation
When Greedy fails (e.g., 0/1 Knapsack where items cannot be split), **DP** caches solutions to **overlapping subproblems**:
- **Top-Down (Memoization):** Recursive function + `dp` cache array; computes only reachable states.
- **Bottom-Up (Tabulation):** Iterative loop filling `dp` table from base cases upward; avoids recursion stack overhead and enables $O(W)$ / $O(1)$ space optimization.

```cpp
// Module 10: Activity Selection (Greedy) + 0/1 Knapsack, LCS, Coin Change, & Edit Distance (DP)
#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int maxActivities(std::vector<std::pair<int, int>>& intervals) {
    // Sort by finish time (second)
    std::sort(intervals.begin(), intervals.end(),
              [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
                  return a.second < b.second;
              });
    int count = 0, lastEnd = -1;
    for (const auto& iv : intervals) {
        if (iv.first >= lastEnd) { ++count; lastEnd = iv.second; }
    }
    return count;
}

int knapsack01(int W, const std::vector<int>& wt, const std::vector<int>& val) {
    std::vector<int> dp(W + 1, 0); // 1D space-optimized tabulation: O(n * W) time, O(W) space
    for (std::size_t i = 0; i < wt.size(); ++i) {
        for (int w = W; w >= wt[i]; --w) {
            dp[w] = std::max(dp[w], val[i] + dp[w - wt[i]]);
        }
    }
    return dp[W];
}

int longestCommonSubsequence(const std::string& a, const std::string& b) {
    int n = static_cast<int>(a.size()), m = static_cast<int>(b.size());
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = 1 + dp[i - 1][j - 1];
            else dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    return dp[n][m];
}

int coinChangeMinCoins(const std::vector<int>& coins, int amount) {
    const int INF = 1e9;
    std::vector<int> dp(amount + 1, INF);
    dp[0] = 0;
    for (int x = 1; x <= amount; ++x) {
        for (int c : coins) {
            if (x >= c && dp[x - c] + 1 < dp[x]) dp[x] = dp[x - c] + 1;
        }
    }
    return dp[amount] >= INF ? -1 : dp[amount];
}

int editDistance(const std::string& a, const std::string& b) {
    int n = static_cast<int>(a.size()), m = static_cast<int>(b.size());
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(m + 1, 0));
    for (int i = 0; i <= n; ++i) dp[i][0] = i;
    for (int j = 0; j <= m; ++j) dp[0][j] = j;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1];
            else dp[i][j] = 1 + std::min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
        }
    }
    return dp[n][m];
}

int main() {
    std::cout << "0/1 Knapsack(W=7): " << knapsack01(7, {1, 3, 4, 5}, {1, 4, 5, 7}) << "\n";
    std::cout << "LCS(abcde, ace): " << longestCommonSubsequence("abcde", "ace") << "\n";
    std::cout << "CoinChange(11): " << coinChangeMinCoins({1, 2, 5}, 11) << "\n";
    std::cout << "EditDist(kitten, sitting): " << editDistance("kitten", "sitting") << "\n";
    return 0;
}
```

---

## Module 11: Master Complexity Cheat Sheet & Interview Revision Checklist

### 11.1 Data Structures Complexity Table

| Data Structure | Access | Search | Insert (End / Head) | Delete | Space |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Static / Dynamic Array (`vector`)** | $O(1)$ | $O(n)$ | $O(1)^*$ / $O(n)$ | $O(n)$ | $O(n)$ |
| **Singly / Doubly Linked List** | $O(n)$ | $O(n)$ | $O(1)$ (with ptr) | $O(1)$ (with ptr) | $O(n)$ |
| **Stack / Queue (`stack` / `queue`)** | $O(1)$ (top/front) | $O(n)$ | $O(1)$ | $O(1)$ | $O(n)$ |
| **Hash Table (`unordered_map`)** | — | $O(1)$ avg / $O(n)$ worst | $O(1)$ avg / $O(n)$ worst | $O(1)$ avg / $O(n)$ worst | $O(n)$ |
| **Binary Search Tree (Unbalanced)** | — | $O(\log n)$ avg / $O(n)$ worst | $O(\log n)$ avg / $O(n)$ worst | $O(\log n)$ avg / $O(n)$ worst | $O(n)$ |
| **AVL / Red-Black Tree (`std::map`)** | — | $O(\log n)$ | $O(\log n)$ | $O(\log n)$ | $O(n)$ |
| **Binary Heap (`priority_queue`)** | $O(1)$ (min/max) | $O(n)$ | $O(\log n)$ | $O(\log n)$ | $O(n)$ |

*\*Amortized $O(1)$ for dynamic array `push_back`.*

### 11.2 Sorting & Graph Algorithms Complexity Table

| Algorithm | Best Time | Average Time | Worst Time | Aux Space | Notes / Key Property |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Binary Search** | $O(1)$ | $O(\log n)$ | $O(\log n)$ | $O(1)$ iter | Requires monotonic/sorted input |
| **Bubble / Insertion Sort** | $O(n)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | Stable, in-place |
| **Selection Sort** | $O(n^2)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | Unstable, minimal swaps ($O(n)$) |
| **Merge Sort** | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(n)$ | Stable, predictable, external sorting |
| **Quick Sort** | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ | $O(\log n)$ avg | In-place, fastest cache locality |
| **Heap Sort** | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(1)$ | In-place, unstable |
| **Counting Sort** | $O(n + k)$ | $O(n + k)$ | $O(n + k)$ | $O(n + k)$ | Stable, integer keys in $[0, k]$ |
| **BFS / DFS / Kahn's TopoSort** | $O(V + E)$ | $O(V + E)$ | $O(V + E)$ | $O(V)$ | BFS gives unweighted shortest path |
| **Dijkstra (Min-Heap)** | $O((V + E)\log V)$ | $O((V + E)\log V)$ | $O((V + E)\log V)$ | $O(V)$ | Non-negative edge weights only |
| **Bellman-Ford** | $O(E)$ | $O(V \cdot E)$ | $O(V \cdot E)$ | $O(V)$ | Handles negative weights & detects cycles |
| **Kruskal's MST (DSU)** | $O(E \log E)$ | $O(E \log E)$ | $O(E \log E)$ | $O(V)$ | Greedy edge-sort + Union-Find |

### 11.3 Pre-Interview Rapid Revision Checklist
- **Array/String?** Check **Two Pointers**, **Sliding Window**, **Prefix Sums**, or **Binary Search on Answer**.
- **Next Greater / Nested Brackets / Expression Parsing?** Use a **Stack** (or **Monotonic Stack**).
- **Shortest Path (Unweighted vs. Weighted)?** Unweighted $\implies$ **BFS**; Non-negative weights $\implies$ **Dijkstra**; Negative weights $\implies$ **Bellman-Ford**.
- **Top-$K$ / Streaming Median / Merge $K$ Lists?** Use a **Heap (`std::priority_queue`)**.
- **Dynamic Connectivity / Cycle in Undirected Graph / MST?** Use **DSU (Union-Find)**.
- **Overlapping Subproblems + Choices?** Formulate DP **State**, **Transition**, **Base Case**, and check if **1D space compression** applies.
