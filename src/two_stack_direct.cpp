#include "evaluator.hpp"
#include <algorithm>
#include <chrono>
#include <stack>

namespace calc {

double evaluateTwoStack(const std::string& expr, EvalMetrics& m) {
    auto t0 = std::chrono::high_resolution_clock::now();
    std::vector<Token> tokens = tokenize(expr);
    auto a0 = std::chrono::high_resolution_clock::now();
    // [Hinglish] Input string ko tokenize/validate karke two-stack direct algorithm ka high-resolution timer start karte hain.

    std::stack<double> values;
    std::stack<char> operators;
    std::size_t peakEl = 0, peakBytes = 0;
    auto recordMem = [&]() {
        peakEl = std::max(peakEl, values.size() + operators.size());
        peakBytes = std::max(peakBytes, values.size() * sizeof(double) + operators.size() * sizeof(char));
    };
    // [Hinglish] Do separate stacks (values & operators) banaye; postfix buffer nahi banta isliye memory footprint bahut chhota rehta hai.

    auto reduceTop = [&]() {
        char op = operators.top(); operators.pop();
        double rhs = values.top(); values.pop();
        double lhs = values.top(); values.pop();
        values.push(applyOperator(lhs, rhs, op));
        recordMem();
    };
    // [Hinglish] reduceTop() 1 operator aur 2 operands pop karke turant calculation karta hai aur sub-result wapas values stack par rakhta hai.

    for (const Token& tok : tokens) {
        if (tok.type == NUMBER) { values.push(tok.value); recordMem(); }
        else if (tok.type == LPAREN) { operators.push('('); recordMem(); }
        else if (tok.type == RPAREN) {
            while (operators.top() != '(') reduceTop();
            operators.pop();
        // [Hinglish] Single-pass loop: number values par aur '(' operators par jata hai; ')' milte hi '(' tak saare inner ops reduce hote hain.

        } else {
            while (!operators.empty() && operators.top() != '(' &&
                   precedence(operators.top()) >= precedence(tok.op)) {
                reduceTop();
            }
            operators.push(tok.op); recordMem();
        }
        // [Hinglish] Naya operator aane par '>=' (left-associativity) check karke equal/high priority wale pending ops ko on-the-fly solve karte hain.
    }

    while (!operators.empty()) reduceTop();
    // [Hinglish] End mein bache hue saare pending operators ko reduceTop() se solve karke single final value banate hain.

    auto t1 = std::chrono::high_resolution_clock::now();
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count();
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    m.peak_aux_elements = peakEl;
    m.peak_aux_bytes = peakBytes;
    return values.top();
    // [Hinglish] Runtime aur peak combined stack metrics record karke final answer (values.top()) return karte hain.
}

}  // namespace calc
