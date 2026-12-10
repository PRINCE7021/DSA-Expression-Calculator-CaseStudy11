#include "evaluator.hpp"
#include <algorithm>
#include <chrono>
#include <stack>

namespace calc {

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m) {
    auto t0 = std::chrono::high_resolution_clock::now();
    std::vector<Token> tokens = tokenize(expr);
    auto a0 = std::chrono::high_resolution_clock::now();
    // [Hinglish] Total timer (t0) start karke expression ko validate/tokenize kiya, phir core algorithm timer (a0) start kiya.

    std::vector<Token> postfix;
    postfix.reserve(tokens.size());
    std::stack<Token> opStack;
    std::size_t peakEl = 0, peakBytes = 0;
    auto recordMem = [&](std::size_t stackLen, std::size_t stackBytes) {
        peakEl = std::max(peakEl, postfix.size() + stackLen);
        peakBytes = std::max(peakBytes, postfix.size() * sizeof(Token) + stackBytes);
    };
    // [Hinglish] Postfix vector aur operator stack banaya; recordMem() har step par peak auxiliary memory (elements + bytes) save karta hai.

    for (const Token& tok : tokens) {
        if (tok.type == NUMBER) postfix.push_back(tok);
        else if (tok.type == LPAREN) opStack.push(tok);
        else if (tok.type == RPAREN) {
            while (opStack.top().type != LPAREN) { postfix.push_back(opStack.top()); opStack.pop(); }
            opStack.pop();
        // [Hinglish] Pass 1 (Shunting Yard): Number seedha postfix mein jata hai; ')' aane par '(' milne tak saare operators pop hote hain.

        } else {
            while (!opStack.empty() && opStack.top().type == OPERATOR &&
                   precedence(opStack.top().op) >= precedence(tok.op)) {
                postfix.push_back(opStack.top()); opStack.pop();
            }
            opStack.push(tok);
        }
        recordMem(opStack.size(), opStack.size() * sizeof(Token));
        // [Hinglish] Naye operator par '>=' (left-associativity) check karke equal ya higher priority wale purane ops pehle nikalte hain.
    }

    while (!opStack.empty()) {
        postfix.push_back(opStack.top()); opStack.pop();
        recordMem(opStack.size(), opStack.size() * sizeof(Token));
    }
    // [Hinglish] Saare tokens process hone ke baad opStack mein bache hue operators postfix ke end mein daal dete hain.

    std::stack<double> valStack;
    for (const Token& tok : postfix) {
        if (tok.type == NUMBER) valStack.push(tok.value);
        else {
            double rhs = valStack.top(); valStack.pop();
            double lhs = valStack.top(); valStack.pop();
            valStack.push(applyOperator(lhs, rhs, tok.op));
        }
        recordMem(valStack.size(), valStack.size() * sizeof(double));
    }
    // [Hinglish] Pass 2 (Postfix Evaluation): Number push hota hai; operator aane par pehle rhs phir lhs pop karke result push karte hain.

    auto t1 = std::chrono::high_resolution_clock::now();
    m.algo_time_us = std::chrono::duration<double, std::micro>(t1 - a0).count();
    m.total_time_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    m.peak_aux_elements = peakEl;
    m.peak_aux_bytes = peakBytes;
    return valStack.top();
    // [Hinglish] Timings aur peak memory metrics save karke final answer return karte hain.
}

}  // namespace calc
