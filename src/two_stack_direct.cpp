#include "evaluator.hpp"                               // Tokenizer aur common helpers include karo
#include <algorithm>                                     // std::max peak tracking ke liye
#include <chrono>                                        // High-resolution execution timer ke liye
#include <stack>                                         // STL LIFO stack container ke liye

namespace calc {                                         // Calculator namespace shuru

double evaluateTwoStack(const std::string& expr, EvalMetrics& m) { // Approach 2: Dijkstra Two-Stack direct evaluator
    auto t0 = std::chrono::high_resolution_clock::now(); // End-to-end timer start
    std::vector<Token> tokens = tokenize(expr);          // String tokenize aur validate karo
    auto a0 = std::chrono::high_resolution_clock::now(); // Core algo timer start (tokenization ke baad)

    std::stack<double> values;                           // Operands rakhne ka stack
    std::stack<char> operators;                          // Operators aur '(' rakhne ka stack
    std::size_t peakEl = 0, peakBytes = 0;               // Peak auxiliary elements aur bytes counters

    auto recordMem = [&]() {                             // Combined stacks ki peak memory track karne lambda
        peakEl = std::max(peakEl, values.size() + operators.size()); // Combined stacks ka peak track karo
        peakBytes = std::max(peakBytes, values.size() * sizeof(double) + operators.size() * sizeof(char)); // Dono stacks ke total bytes track karo
    };                                                   // recordMem lambda band

    auto reduceTop = [&]() {                             // Top operator aur 2 values turant solve karne ka lambda
        char op = operators.top();                       // Top pending operator uthao
        operators.pop();                                 // Operator pop karo
        double rhs = values.top();                       // Pehle right operand uthao
        values.pop();                                    // rhs pop karo
        double lhs = values.top();                       // Phir left operand uthao
        values.pop();                                    // lhs pop karo
        values.push(applyOperator(lhs, rhs, op));        // Solve karke result wapas push karo
        recordMem();                                     // Reduction ke baad memory check karo
    };                                                   // reduceTop lambda band

    for (const Token& tok : tokens) {                    // Single pass: Har token par loop chalao
        if (tok.type == NUMBER) {                        // Agar token NUMBER hai
            values.push(tok.value);                      // Number ko values stack par push karo
            recordMem();                                 // Push ke baad memory update karo
        } else if (tok.type == LPAREN) {                 // Agar opening bracket '(' mila
            operators.push('(');                         // '(' barrier push karo
            recordMem();                                 // Push ke baad memory update karo
        } else if (tok.type == RPAREN) {                 // Agar closing bracket ')' mila
            while (operators.top() != '(') {             // Matching '(' milne tak solve karo
                reduceTop();                             // '(' milne tak andar ke ops turant solve karo
            }                                            // Bracket inside loop band
            operators.pop();                             // Matching '(' discard karo
        } else {                                         // Binary operator (+, -, *, /) aaya
            while (!operators.empty() && operators.top() != '(' && // '(' ke baad pending op check karo
                   precedence(operators.top()) >= precedence(tok.op)) { // >= se left-associativity maintain hogi
                reduceTop();                             // Higher/equal op pehle reduce karo
            }                                            // Precedence reduction loop band
            operators.push(tok.op);                      // Current operator push karo
            recordMem();                                 // Push ke baad memory update karo
        }                                                // Token type if-else block band
    }                                                    // Single-pass token loop band

    while (!operators.empty()) {                         // Remaining operators end mein reduce karo
        reduceTop();                                     // Bache hue pending ops end mein solve karo
    }                                                    // Final cleanup loop band

    auto t1 = std::chrono::high_resolution_clock::now(); // End timer capture
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count(); // Sirf core algo microseconds save karo
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count(); // Total end-to-end microseconds save karo
    m.peak_aux_elements = peakEl;                        // Peak auxiliary elements metric store karo
    m.peak_aux_bytes = peakBytes;                        // Peak auxiliary bytes metric store karo
    return values.top();                                 // Final single answer return karo
}                                                        // evaluateTwoStack function band

}                                                        // calc namespace yahan band
