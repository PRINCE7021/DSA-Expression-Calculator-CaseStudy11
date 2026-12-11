#include "evaluator.hpp"
#include <algorithm>
#include <chrono>
#include <stack>

namespace calc {

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m) {
    auto t0 = std::chrono::high_resolution_clock::now(); // End-to-end timer start
    std::vector<Token> tokens = tokenize(expr);          // String tokenize aur validate karo
    auto a0 = std::chrono::high_resolution_clock::now(); // Core algo timer start

    std::vector<Token> postfix;
    postfix.reserve(tokens.size());
    std::stack<Token> opStack;
    std::size_t peakEl = 0, peakBytes = 0;

    auto recordMem = [&](std::size_t stackLen, std::size_t stackBytes) {
        peakEl = std::max(peakEl, postfix.size() + stackLen);
        peakBytes = std::max(peakBytes, postfix.size() * sizeof(Token) + stackBytes);
    };

    for (const Token& tok : tokens) {
        if (tok.type == NUMBER) {
            postfix.push_back(tok);                      // Number seedha postfix mein daalo
        } else if (tok.type == LPAREN) {
            opStack.push(tok);                           // '(' stack par barrier ke liye push karo
        } else if (tok.type == RPAREN) {
            while (opStack.top().type != LPAREN) {
                postfix.push_back(opStack.top());        // '(' milne tak top op postfix mein bhejo
                opStack.pop();                           // Operator stack se pop karo
            }
            opStack.pop();                               // Matching '(' discard karo
        } else {
            while (!opStack.empty() && opStack.top().type == OPERATOR &&
                   precedence(opStack.top().op) >= precedence(tok.op)) { // >= se left-associativity maintain hogi
                postfix.push_back(opStack.top());        // Higher/equal op pehle postfix mein daalo
                opStack.pop();                           // Purana op pop karo
            }
            opStack.push(tok);                           // Naya operator stack par push karo
        }
        recordMem(opStack.size(), opStack.size() * sizeof(Token)); // Pass 1 memory track karo
    }

    while (!opStack.empty()) {
        postfix.push_back(opStack.top());                // Bache hue operators postfix mein daalo
        opStack.pop();
        recordMem(opStack.size(), opStack.size() * sizeof(Token));
    }

    std::stack<double> valStack;
    for (const Token& tok : postfix) {
        if (tok.type == NUMBER) {
            valStack.push(tok.value);                    // Value stack par number push karo
        } else {
            double rhs = valStack.top(); valStack.pop(); // Pehle right operand pop karo
            double lhs = valStack.top(); valStack.pop(); // Phir left operand pop karo
            valStack.push(applyOperator(lhs, rhs, tok.op)); // Solve karke result push karo
        }
        recordMem(valStack.size(), valStack.size() * sizeof(double)); // Pass 2 memory track karo
    }

    auto t1 = std::chrono::high_resolution_clock::now(); // End timer capture
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count();
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    m.peak_aux_elements = peakEl;
    m.peak_aux_bytes = peakBytes;
    return valStack.top();                               // Final calculated result return karo
}

}  // namespace calc
