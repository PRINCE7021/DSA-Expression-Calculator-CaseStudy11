#include "evaluator.hpp"
#include <algorithm>
#include <chrono>
#include <stack>

namespace calc {

// Approach 1: Shunting Yard (Infix -> Postfix) + Postfix Stack Evaluation
double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m) {
    auto t0 = std::chrono::high_resolution_clock::now();
    std::vector<Token> tokens = tokenize(expr); // Validate & tokenize input
    auto a0 = std::chrono::high_resolution_clock::now();

    std::vector<Token> postfix;
    postfix.reserve(tokens.size());
    std::stack<Token> opStack;
    std::size_t peakEl = 0, peakBytes = 0;
    auto track = [&](std::size_t n, std::size_t b) {
        peakEl = std::max(peakEl, postfix.size() + n);
        peakBytes = std::max(peakBytes, postfix.size() * sizeof(Token) + b);
    };

    // Pass 1: Convert Infix tokens to Postfix (Reverse Polish Notation)
    for (const Token& t : tokens) {
        if (t.type == NUMBER) postfix.push_back(t);
        else if (t.type == LPAREN) opStack.push(t);
        else if (t.type == RPAREN) {
            while (opStack.top().type != LPAREN) { postfix.push_back(opStack.top()); opStack.pop(); }
            opStack.pop(); // Discard '('
        } else {
            // Left-associative: pop operators with >= precedence before pushing t
            while (!opStack.empty() && opStack.top().type == OPERATOR &&
                   precedence(opStack.top().op) >= precedence(t.op)) {
                postfix.push_back(opStack.top()); opStack.pop();
            }
            opStack.push(t);
        }
        track(opStack.size(), opStack.size() * sizeof(Token));
    }
    while (!opStack.empty()) {
        postfix.push_back(opStack.top()); opStack.pop();
        track(opStack.size(), opStack.size() * sizeof(Token));
    }

    // Pass 2: Evaluate Postfix vector using a numeric operand stack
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

    auto t1 = std::chrono::high_resolution_clock::now();
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count();
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    m.peak_aux_elements = peakEl;
    m.peak_aux_bytes = peakBytes;
    return valStack.top();
}

}  // namespace calc
