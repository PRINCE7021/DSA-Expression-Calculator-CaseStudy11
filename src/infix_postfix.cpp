#include "evaluator.hpp"
#include <algorithm>
#include <chrono>
#include <stack>

namespace calc {

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m) {
    auto t0 = std::chrono::high_resolution_clock::now();
    std::vector<Token> tokens = tokenize(expr);
    auto a0 = std::chrono::high_resolution_clock::now();
    // [Hinglish] Start timer (t0) leke string ko tokens mein convert kiya, phir a0 se core algorithm ka timer start kiya.

    std::vector<Token> postfix;
    postfix.reserve(tokens.size());
    std::stack<Token> opStack;
    std::size_t peakEl = 0, peakBytes = 0;
    auto track = [&](std::size_t n, std::size_t b) {
        peakEl = std::max(peakEl, postfix.size() + n);
        peakBytes = std::max(peakBytes, postfix.size() * sizeof(Token) + b);
    };
    // [Hinglish] Postfix output vector aur operator stack banaya; track() lambda har step par peak auxiliary memory record karta hai.

    for (const Token& t : tokens) {
        if (t.type == NUMBER) postfix.push_back(t);
        else if (t.type == LPAREN) opStack.push(t);
        else if (t.type == RPAREN) {
            while (opStack.top().type != LPAREN) { postfix.push_back(opStack.top()); opStack.pop(); }
            opStack.pop();
        // [Hinglish] Pass 1 (Shunting Yard): Number seedha postfix mein jata hai, '(' barrier banta hai, aur ')' aane par '(' tak sab pop hota hai.

        } else {
            while (!opStack.empty() && opStack.top().type == OPERATOR &&
                   precedence(opStack.top().op) >= precedence(t.op)) {
                postfix.push_back(opStack.top()); opStack.pop();
            }
            opStack.push(t);
        }
        track(opStack.size(), opStack.size() * sizeof(Token));
        // [Hinglish] Operator aane par '>=' rule (left-associativity) se equal ya higher precedence wale purane operators pehle postfix mein pop hote hain.
    }

    while (!opStack.empty()) {
        postfix.push_back(opStack.top()); opStack.pop();
        track(opStack.size(), opStack.size() * sizeof(Token));
    }
    // [Hinglish] Tokens khatam hone ke baad opStack mein bache hue saare operators postfix ke end mein daal dete hain.

    std::stack<double> valStack;
    for (const Token& t : postfix) {
        if (t.type == NUMBER) valStack.push(t.value);
        else {
            double rhs = valStack.top(); valStack.pop();
            double lhs = valStack.top(); valStack.pop();
            valStack.push(applyOperator(lhs, rhs, t.op));
        }
        track(valStack.size(), valStack.size() * sizeof(double));
    }
    // [Hinglish] Pass 2 (Postfix Eval): Number push hota hai; operator aane par 2 operands (pehle rhs, phir lhs) pop karke result push karte hain.

    auto t1 = std::chrono::high_resolution_clock::now();
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count();
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    m.peak_aux_elements = peakEl;
    m.peak_aux_bytes = peakBytes;
    return valStack.top();
    // [Hinglish] End timer leke microseconds aur peak memory metrics struct mein save karte hain, aur final answer return karte hain.
}

}  // namespace calc
