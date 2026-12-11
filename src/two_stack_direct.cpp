#include "evaluator.hpp"                                // Shared tokenizer, precedence rules, applyOperator aur EvalMetrics include kar rahe hain
#include <algorithm>                                    // std::max() peak combined stack memory track karne ke liye
#include <chrono>                                       // std::chrono::high_resolution_clock microsecond timing ke liye
#include <stack>                                        // std::stack (LIFO ADT) parallel values aur operators stacks ke liye

namespace calc {                                        // calc namespace start

// Approach 2: Dijkstra's Two-Stack Direct Evaluator (Single-Pass Online Evaluation)
double evaluateTwoStack(const std::string& expr, EvalMetrics& m) {
    auto t0 = std::chrono::high_resolution_clock::now(); // End-to-end execution timer (t0) start kar rahe hain
    std::vector<Token> tokens = tokenize(expr);         // Raw string ko validate aur tokenize kar rahe hain
    auto a0 = std::chrono::high_resolution_clock::now(); // Core two-stack algorithm timer (a0) start kar rahe hain

    std::stack<double> values;                          // Operand numbers aur intermediate results store karne ka stack
    std::stack<char> operators;                         // Pending operators aur '(' barriers store karne ka stack
    std::size_t peakEl = 0;                             // Peak combined stack elements count track karne ke liye
    std::size_t peakBytes = 0;                          // Peak combined stack bytes track karne ke liye

    // Lambda helper: dono stacks (values + operators) ka combined size track karta hai (koi postfix array nahi banta)
    auto recordMem = [&]() {
        peakEl = std::max(peakEl, values.size() + operators.size()); // Combined element count update kar rahe hain
        peakBytes = std::max(peakBytes, values.size() * sizeof(double) + operators.size() * sizeof(char)); // Combined bytes update kar rahe hain
    };

    // Lambda helper: stack ke top se 1 operator aur 2 values pop karke turant solve karta hai
    auto reduceTop = [&]() {
        char op = operators.top();                      // Top pending operator read kiya
        operators.pop();                                // Operator stack se pop kiya
        double rhs = values.top();                      // Pehle right-hand operand (rhs) top se uthaya
        values.pop();                                   // rhs ko values stack se pop kiya
        double lhs = values.top();                      // Phir left-hand operand (lhs) top se uthaya
        values.pop();                                   // lhs ko values stack se pop kiya
        values.push(applyOperator(lhs, rhs, op));       // (lhs op rhs) calculate karke result wapas values stack par push kiya
        recordMem();                                    // Reduction ke baad memory metrics update kiye
    };

    // ==================== SINGLE-PASS ONLINE EVALUATION ====================
    for (const Token& tok : tokens) {                   // Tokens ko ek hi pass mein left-to-right process kar rahe hain
        if (tok.type == NUMBER) {                       // Agar token ek numeric value hai
            values.push(tok.value);                     // Number ko seedha values stack par push karo
            recordMem();                                // Peak memory update karo
        } else if (tok.type == LPAREN) {                // Agar token opening bracket '(' hai
            operators.push('(');                        // '(' ko operators stack par boundary marker ke roop mein push karo
            recordMem();                                // Peak memory update karo
        } else if (tok.type == RPAREN) {                // Agar token closing bracket ')' hai
            while (operators.top() != '(') {            // Jab tak matching '(' na mile, andar ke saare ops evaluate karo
                reduceTop();                            // Top operator aur 2 values ko turant reduce (solve) karo
            }
            operators.pop();                            // Matching '(' ko operators stack se discard (pop) kar do
        } else {                                        // Agar token binary operator (+, -, *, /) hai
            // Eager Left-Associative Reduction: agar purana op >= current op hai toh pehle purana op solve karo
            while (!operators.empty() && operators.top() != '(' &&
                   precedence(operators.top()) >= precedence(tok.op)) {
                reduceTop();                            // Higher ya equal precedence wale pending operator ko on-the-fly solve karo
            }
            operators.push(tok.op);                     // Ab current operator ko operators stack par push karo
            recordMem();                                // Peak memory update karo
        }
    }

    while (!operators.empty()) {                        // Expression ke end par bache hue saare pending operators solve karo
        reduceTop();                                    // Ek-ek karke baaki bache operations reduce karo
    }

    auto t1 = std::chrono::high_resolution_clock::now(); // Evaluation finish hone par end timer (t1) capture kiya
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count();  // Core two-stack algorithm time save kiya
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count(); // Total end-to-end time save kiya
    m.peak_aux_elements = peakEl;                       // Peak combined stack elements metric save kiya
    m.peak_aux_bytes = peakBytes;                       // Peak combined stack bytes metric save kiya
    return values.top();                                // Values stack par bacha aakhri single result return karo
}

}  // namespace calc                                    // calc namespace end
