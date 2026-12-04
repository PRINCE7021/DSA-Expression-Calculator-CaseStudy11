#include "evaluator.hpp"
#include <algorithm>
#include <chrono>
#include <stack>

namespace calc {

// Approach 2: Dijkstra's Two-Stack Direct Evaluator (Single-Pass Online)
double evaluateTwoStack(const std::string& expr, EvalMetrics& m) {
    auto t0 = std::chrono::high_resolution_clock::now();
    std::vector<Token> tokens = tokenize(expr); // Validate & tokenize input
    auto a0 = std::chrono::high_resolution_clock::now();

    std::stack<double> vals; // Operand values stack
    std::stack<char> ops;    // Operators & '(' stack
    std::size_t peakEl = 0, peakBytes = 0;

    auto track = [&]() {
        peakEl = std::max(peakEl, vals.size() + ops.size());
        peakBytes = std::max(peakBytes, vals.size() * sizeof(double) + ops.size() * sizeof(char));
    };

    // Pop 1 operator and 2 operands, compute result, and push back onto vals
    auto reduce = [&]() {
        char op = ops.top(); ops.pop();
        double rhs = vals.top(); vals.pop();
        double lhs = vals.top(); vals.pop();
        vals.push(applyOperator(lhs, rhs, op));
        track();
    };

    // Single pass: eagerly evaluate subexpressions without building postfix array
    for (const Token& t : tokens) {
        if (t.type == NUMBER) { vals.push(t.value); track(); }
        else if (t.type == LPAREN) { ops.push('('); track(); }
        else if (t.type == RPAREN) {
            while (ops.top() != '(') reduce(); // Reduce everything inside '(...)'
            ops.pop();                         // Discard '('
        } else {
            // Left-associative: reduce pending ops with >= precedence first
            while (!ops.empty() && ops.top() != '(' && precedence(ops.top()) >= precedence(t.op))
                reduce();
            ops.push(t.op); track();
        }
    }
    while (!ops.empty()) reduce(); // Drain remaining operators

    auto t1 = std::chrono::high_resolution_clock::now();
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count();
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    m.peak_aux_elements = peakEl;
    m.peak_aux_bytes = peakBytes;
    return vals.top();
}

}  // namespace calc
