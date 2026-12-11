#include "evaluator.hpp"
#include <algorithm>
#include <chrono>
#include <stack>

namespace calc {

double evaluateTwoStack(const std::string& expr, EvalMetrics& m) {
    auto t0 = std::chrono::high_resolution_clock::now(); // End-to-end timer start
    std::vector<Token> tokens = tokenize(expr);          // String tokenize aur validate karo
    auto a0 = std::chrono::high_resolution_clock::now(); // Core algo timer start

    std::stack<double> values;                           // Operands rakhne ka stack
    std::stack<char> operators;                          // Operators aur '(' rakhne ka stack
    std::size_t peakEl = 0, peakBytes = 0;

    auto recordMem = [&]() {
        peakEl = std::max(peakEl, values.size() + operators.size()); // Combined stacks ka peak track karo
        peakBytes = std::max(peakBytes, values.size() * sizeof(double) + operators.size() * sizeof(char));
    };

    auto reduceTop = [&]() {
        char op = operators.top();                       // Top pending operator uthao
        operators.pop();                                 // Operator pop karo
        double rhs = values.top();                       // Pehle right operand uthao
        values.pop();                                    // rhs pop karo
        double lhs = values.top();                       // Phir left operand uthao
        values.pop();                                    // lhs pop karo
        values.push(applyOperator(lhs, rhs, op));        // Solve karke result wapas push karo
        recordMem();
    };

    for (const Token& tok : tokens) {
        if (tok.type == NUMBER) {
            values.push(tok.value);                      // Number ko values stack par push karo
            recordMem();
        } else if (tok.type == LPAREN) {
            operators.push('(');                         // '(' barrier push karo
            recordMem();
        } else if (tok.type == RPAREN) {
            while (operators.top() != '(') {
                reduceTop();                             // '(' milne tak andar ke ops turant solve karo
            }
            operators.pop();                             // Matching '(' discard karo
        } else {
            while (!operators.empty() && operators.top() != '(' &&
                   precedence(operators.top()) >= precedence(tok.op)) { // >= se left-associativity maintain hogi
                reduceTop();                             // Higher/equal op pehle reduce karo
            }
            operators.push(tok.op);                      // Current operator push karo
            recordMem();
        }
    }

    while (!operators.empty()) {
        reduceTop();                                     // Bache hue pending ops end mein solve karo
    }

    auto t1 = std::chrono::high_resolution_clock::now(); // End timer capture
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count();
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    m.peak_aux_elements = peakEl;
    m.peak_aux_bytes = peakBytes;
    return values.top();                                 // Final single answer return karo
}

}  // namespace calc
