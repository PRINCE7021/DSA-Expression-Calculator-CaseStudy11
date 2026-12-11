#include "evaluator.hpp"                                // Shared tokenizer, precedence rules, applyOperator aur EvalMetrics include kar rahe hain
#include <algorithm>                                    // std::max() peak auxiliary memory track karne ke liye
#include <chrono>                                       // std::chrono::high_resolution_clock microsecond timing ke liye
#include <stack>                                        // std::stack (LIFO ADT) Shunting Yard aur Postfix evaluation ke liye

namespace calc {                                        // calc namespace start

// Approach 1: Shunting Yard (Infix -> Postfix) followed by Postfix Stack Evaluation
double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m) {
    auto t0 = std::chrono::high_resolution_clock::now(); // End-to-end execution timer (t0) start kar rahe hain
    std::vector<Token> tokens = tokenize(expr);         // Raw infix string ko validated Token list mein convert kar rahe hain
    auto a0 = std::chrono::high_resolution_clock::now(); // Core algorithm timer (a0) start kar rahe hain (tokenization ke baad)

    std::vector<Token> postfix;                         // Pass 1 ka output (RPN/Postfix tokens) store karne ka vector
    postfix.reserve(tokens.size());                     // Re-allocation overhead bachane ke liye memory pehle reserve ki
    std::stack<Token> opStack;                          // Operator aur '(' temporarily hold karne ke liye LIFO stack
    std::size_t peakEl = 0;                             // Peak auxiliary elements count track karne ka variable
    std::size_t peakBytes = 0;                          // Peak auxiliary bytes count track karne ka variable

    // Lambda helper: har step par active auxiliary memory (postfix buffer + stack) record karta hai
    auto recordMem = [&](std::size_t stackLen, std::size_t stackBytes) {
        peakEl = std::max(peakEl, postfix.size() + stackLen);                 // Max active elements update kar rahe hain
        peakBytes = std::max(peakBytes, postfix.size() * sizeof(Token) + stackBytes); // Max active bytes update kar rahe hain
    };

    // ==================== PASS 1: INFIX TO POSTFIX (SHUNTING YARD) ====================
    for (const Token& tok : tokens) {                   // Har validated token ko left-to-right scan kar rahe hain
        if (tok.type == NUMBER) {                       // Agar token ek numeric value hai
            postfix.push_back(tok);                     // Number ko seedha postfix output vector mein bhej do
        } else if (tok.type == LPAREN) {                // Agar token opening bracket '(' hai
            opStack.push(tok);                          // '(' ko operator stack par precedence barrier ke roop mein push karo
        } else if (tok.type == RPAREN) {                // Agar token closing bracket ')' hai
            while (opStack.top().type != LPAREN) {      // Jab tak stack ke top par matching '(' na mil jaye
                postfix.push_back(opStack.top());       // Top operator ko postfix vector mein daalo
                opStack.pop();                          // Aur us operator ko stack se pop kar do
            }
            opStack.pop();                              // Matching '(' ko stack se discard (pop) kar do
        } else {                                        // Agar token binary operator (+, -, *, /) hai
            // Precedence aur Left-Associativity rule: agar top op >= current op ho toh pehle top solve/emit hoga
            while (!opStack.empty() && opStack.top().type == OPERATOR &&
                   precedence(opStack.top().op) >= precedence(tok.op)) {
                postfix.push_back(opStack.top());       // Higher ya equal precedence wale purane operator ko postfix mein bhejo
                opStack.pop();                          // Aur us purane operator ko stack se hata do
            }
            opStack.push(tok);                          // Ab current incoming operator ko stack par push karo
        }
        recordMem(opStack.size(), opStack.size() * sizeof(Token)); // Is token ke baad ki peak auxiliary memory record karo
    }

    while (!opStack.empty()) {                          // Tokens khatam hone ke baad opStack mein bache operators ko drain karo
        postfix.push_back(opStack.top());               // Bache hue top operator ko postfix ke end mein push karo
        opStack.pop();                                  // Stack se pop karo
        recordMem(opStack.size(), opStack.size() * sizeof(Token)); // Drain step par bhi peak memory check karo
    }

    // ==================== PASS 2: POSTFIX STACK EVALUATION ====================
    std::stack<double> valStack;                        // Postfix evaluate karte waqt operands aur intermediate results rakhne ka stack
    for (const Token& tok : postfix) {                  // Postfix vector ke har token ko left-to-right scan kar rahe hain
        if (tok.type == NUMBER) {                       // Agar token ek number hai
            valStack.push(tok.value);                   // Us numeric value ko evaluation stack par push karo
        } else {                                        // Agar token ek operator (+, -, *, /) hai
            double rhs = valStack.top();                // Pehle top element nikalte hain jo right-hand operand (rhs) hota hai
            valStack.pop();                             // rhs ko stack se pop kar diya
            double lhs = valStack.top();                // Agla top element left-hand operand (lhs) hota hai
            valStack.pop();                             // lhs ko stack se pop kar diya
            valStack.push(applyOperator(lhs, rhs, tok.op)); // (lhs op rhs) calculate karke result wapas valStack par push karo
        }
        recordMem(valStack.size(), valStack.size() * sizeof(double)); // Postfix vector + valStack ki combined peak memory update karo
    }

    auto t1 = std::chrono::high_resolution_clock::now(); // Execution complete hone par end timer (t1) capture kiya
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count();  // Core algorithm duration microseconds mein save ki
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count(); // Total duration (with tokenization) save ki
    m.peak_aux_elements = peakEl;                       // Peak auxiliary elements metric struct mein store kiye
    m.peak_aux_bytes = peakBytes;                       // Peak auxiliary bytes metric struct mein store kiye
    return valStack.top();                              // Evaluation ke baad valStack par bacha final single answer return karo
}

}  // namespace calc                                    // calc namespace end
