#include "evaluator.hpp"
#include <algorithm>
#include <chrono>
#include <stack>

namespace calc {

double evaluateTwoStack(const std::string& expr, EvalMetrics& m) {
    auto t0 = std::chrono::high_resolution_clock::now();
    std::vector<Token> tokens = tokenize(expr);
    auto a0 = std::chrono::high_resolution_clock::now();
    // [Hinglish] Tokenization aur validation ke baad core two-stack algorithm ka high-resolution timer start karte hain.

    std::stack<double> vals;
    std::stack<char> ops;
    std::size_t peakEl = 0, peakBytes = 0;
    auto track = [&]() {
        peakEl = std::max(peakEl, vals.size() + ops.size());
        peakBytes = std::max(peakBytes, vals.size() * sizeof(double) + ops.size() * sizeof(char));
    };
    // [Hinglish] 2 separate stacks (vals for numbers, ops for operators/'(') banaye; koi postfix vector nahi banega isliye memory bahut kam lagti hai.

    auto reduce = [&]() {
        char op = ops.top(); ops.pop();
        double rhs = vals.top(); vals.pop();
        double lhs = vals.top(); vals.pop();
        vals.push(applyOperator(lhs, rhs, op));
        track();
    };
    // [Hinglish] reduce() helper turant 1 operator aur 2 values pop karke calculation karta hai aur sub-result wapas vals stack par push karta hai.

    for (const Token& t : tokens) {
        if (t.type == NUMBER) { vals.push(t.value); track(); }
        else if (t.type == LPAREN) { ops.push('('); track(); }
        else if (t.type == RPAREN) {
            while (ops.top() != '(') reduce();
            ops.pop();
        // [Hinglish] Single-pass loop: number vals par aur '(' ops par jata hai; ')' aate hi '(' milne tak saare inner operations turant reduce hote hain.

        } else {
            while (!ops.empty() && ops.top() != '(' && precedence(ops.top()) >= precedence(t.op))
                reduce();
            ops.push(t.op); track();
        }
        // [Hinglish] Naya operator aane par '>=' (left-associativity) check karke pehle wale equal/high precedence ops ko on-the-fly reduce karte hain.
    }

    while (!ops.empty()) reduce();
    // [Hinglish] Expression ke end par ops stack mein bache hue saare pending operators ko reduce karke final single value banate hain.

    auto t1 = std::chrono::high_resolution_clock::now();
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count();
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    m.peak_aux_elements = peakEl;
    m.peak_aux_bytes = peakBytes;
    return vals.top();
    // [Hinglish] Total time, algo time, aur peak combined stack size record karke vals.top() (exact result) return karte hain.
}

}  // namespace calc
