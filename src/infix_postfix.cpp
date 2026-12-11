#include "evaluator.hpp"                               // Tokenizer aur common helpers include karo
#include <algorithm>                                     // std::max peak tracking ke liye
#include <chrono>                                        // High-resolution execution timer ke liye
#include <sstream>                                       // Optional Postfix RPN string format karne ke liye
#include <stack>                                         // STL LIFO stack container ke liye

namespace calc {                                         // Calculator namespace shuru

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m) { // Approach 1: Shunting Yard + Postfix eval
    auto t0 = std::chrono::high_resolution_clock::now(); // End-to-end timer start
    std::vector<Token> tokens = tokenize(expr);          // String tokenize aur validate karo
    auto a0 = std::chrono::high_resolution_clock::now(); // Core algo timer start (tokenization ke baad)

    std::vector<Token> postfix;                          // Pass 1 ka output postfix vector
    postfix.reserve(tokens.size());                      // Reallocations avoid karne memory reserve karo
    std::stack<Token> opStack;                           // Pending operators aur '(' ke liye stack
    std::size_t peakEl = 0, peakBytes = 0;               // Peak auxiliary elements aur bytes counters

    auto recordMem = [&](std::size_t stackLen, std::size_t stackBytes) { // Peak aux memory update karne ka lambda
        peakEl = std::max(peakEl, postfix.size() + stackLen); // Postfix + active stack max count track karo
        peakBytes = std::max(peakBytes, postfix.size() * sizeof(Token) + stackBytes); // Exact byte footprint track karo
    };                                                   // recordMem lambda band

    for (const Token& tok : tokens) {                    // Pass 1: Har infix token par loop chalao
        if (tok.type == NUMBER) {                        // Agar token NUMBER hai
            postfix.push_back(tok);                      // Number seedha postfix mein daalo
        } else if (tok.type == LPAREN) {                 // Agar opening bracket '(' mila
            opStack.push(tok);                           // '(' stack par barrier ke liye push karo
        } else if (tok.type == RPAREN) {                 // Agar closing bracket ')' mila
            while (opStack.top().type != LPAREN) {       // Matching '(' milne tak loop chalao
                postfix.push_back(opStack.top());        // '(' milne tak top op postfix mein bhejo
                opStack.pop();                           // Operator stack se pop karo
            }                                            // Inner bracket flush loop band
            opStack.pop();                               // Matching '(' discard karo
        } else {                                         // Binary operator (+, -, *, /) aaya
            while (!opStack.empty() && opStack.top().type == OPERATOR && // Stack top par operator check karo
                   precedence(opStack.top().op) >= precedence(tok.op)) { // >= se left-associativity maintain hogi
                postfix.push_back(opStack.top());        // Higher/equal op pehle postfix mein daalo
                opStack.pop();                           // Purana op pop karo
            }                                            // Precedence pop loop band
            opStack.push(tok);                           // Naya operator stack par push karo
        }                                                // Token type if-else block band
        recordMem(opStack.size(), opStack.size() * sizeof(Token)); // Pass 1 memory track karo
    }                                                    // Pass 1 token loop band

    while (!opStack.empty()) {                           // Bache hue operators stack se nikalo
        postfix.push_back(opStack.top());                // Bache hue operators postfix mein daalo
        opStack.pop();                                   // Operator pop karo
        recordMem(opStack.size(), opStack.size() * sizeof(Token)); // Remaining flush memory update karo
    }                                                    // Postfix conversion complete

    std::stack<double> valStack;                         // Pass 2: Postfix evaluation ka value stack
    for (const Token& tok : postfix) {                   // Postfix tokens par left-to-right loop
        if (tok.type == NUMBER) {                        // Agar postfix token number hai
            valStack.push(tok.value);                    // Value stack par number push karo
        } else {                                         // Agar postfix token operator hai
            double rhs = valStack.top(); valStack.pop(); // Pehle right operand pop karo
            double lhs = valStack.top(); valStack.pop(); // Phir left operand pop karo
            valStack.push(applyOperator(lhs, rhs, tok.op)); // Solve karke result push karo
        }                                                // Postfix eval branch band
        recordMem(valStack.size(), valStack.size() * sizeof(double)); // Pass 2 memory track karo
    }                                                    // Pass 2 evaluation loop band

    auto t1 = std::chrono::high_resolution_clock::now(); // End timer capture
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count(); // Sirf core algo microseconds save karo
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count(); // Total end-to-end microseconds save karo
    m.peak_aux_elements = peakEl;                        // Peak auxiliary elements metric store karo
    m.peak_aux_bytes = peakBytes;                        // Peak auxiliary bytes metric store karo
    if (m.want_rpn) { std::ostringstream rs; for (const Token& t : postfix) { if (t.type == NUMBER) rs << t.value << ' '; else rs << t.op << ' '; } m.rpn = rs.str(); } // Optional Postfix RPN string save karo
    return valStack.top();                               // Final calculated result return karo
}                                                        // evaluateInfixPostfix function band

}                                                        // calc namespace yahan band
