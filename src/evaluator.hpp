#ifndef EVALUATOR_HPP
#define EVALUATOR_HPP
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

namespace calc {
enum TokenType { NUMBER, OPERATOR, LPAREN, RPAREN };
struct Token { TokenType type; double value; char op; std::size_t pos; };
struct EvalMetrics { double total_time_us = 0, algo_time_us = 0; std::size_t peak_aux_elements = 0, peak_aux_bytes = 0; };
// [Hinglish] Is block mein Token types (NUMBER, OPERATOR, LPAREN, RPAREN) aur EvalMetrics struct define kiye hain
// jo har run ka execution time (microseconds) aur peak auxiliary memory store karte hain.

inline int precedence(char op) { return (op == '*' || op == '/') ? 2 : (op == '+' || op == '-') ? 1 : 0; }
// [Hinglish] Operator precedence rule: '*' aur '/' ko level 2 (high priority) aur '+' aur '-' ko level 1 (low priority) diya hai.

inline double applyOperator(double a, double b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (std::fabs(b) < 1e-12) throw std::runtime_error("Math Error: Division by zero");
    return a / b;
}
// [Hinglish] Yeh helper 2 operands (a, b) par binary operation chalata hai; '/' ke time agar denominator zero ya
// floating-point cancellation se < 1e-12 ho (jaise 0.1+0.2-0.3), toh turant Math Error throw karta hai.

inline std::vector<Token> tokenize(const std::string& s) {
    std::vector<Token> tok;
    bool needOpnd = true, prevLP = false, prevOp = false;
    int depth = 0;
    for (std::size_t i = 0; i < s.size();) {
        unsigned char ch = static_cast<unsigned char>(s[i]);
        if (std::isspace(ch)) { ++i; continue; }
        // [Hinglish] Whitespace (space, tab, newline) ko safely skip karte hain taaki spacing ka koi effect na pade.

        if (std::isdigit(ch) || s[i] == '.') {
            if (!needOpnd) throw std::runtime_error("Syntax Error: Missing operator");
            std::size_t st = i, dots = 0, digs = 0;
            while (i < s.size() && (std::isdigit(static_cast<unsigned char>(s[i])) || s[i] == '.'))
                dots += (s[i] == '.'), digs += (s[i] != '.'), ++i;
            if (!digs || dots > 1 || s[i - 1] == '.') throw std::runtime_error("Lexical Error: Invalid number");
            tok.push_back({NUMBER, std::strtod(s.substr(st, i - st).c_str(), nullptr), 0, st});
            needOpnd = prevLP = prevOp = false;
        // [Hinglish] Multi-digit integer aur decimal number parse karta hai; '3.1.4' ya akela '.' aaye toh Lexical Error deta hai,
        // aur agar number ke baad seedha number aaye (bina operator) toh Syntax Error pakadta hai.

        } else if (s[i] == '+' || s[i] == '-' || s[i] == '*' || s[i] == '/') {
            if (needOpnd) throw std::runtime_error(prevOp ? "Syntax Error: Consecutive operators" : "Syntax Error: Missing operand");
            tok.push_back({OPERATOR, 0, s[i], i});
            needOpnd = prevOp = true; prevLP = false; ++i;
        // [Hinglish] Binary operator check: agar pehle se operator expect nahi tha (jaise '5 + * 3' ya '* 5'), toh error throw karta hai.

        } else if (s[i] == '(') {
            if (!needOpnd) throw std::runtime_error("Syntax Error: Missing operator before '('");
            tok.push_back({LPAREN, 0, '(', i});
            needOpnd = prevLP = true; prevOp = false; ++depth; ++i;
        // [Hinglish] Opening '(' par implicit multiplication ('5 (2+3)') rokta hai aur bracket nesting depth +1 karta hai.

        } else if (s[i] == ')') {
            if (prevLP) throw std::runtime_error("Syntax Error: Empty parentheses '()'");
            if (needOpnd) throw std::runtime_error("Syntax Error: Missing operand before ')'");
            if (--depth < 0) throw std::runtime_error("Syntax Error: Unbalanced parentheses: extra ')'");
            tok.push_back({RPAREN, 0, ')', i});
            needOpnd = prevLP = prevOp = false; ++i;
        // [Hinglish] Closing ')' par empty '()', trailing operator '(5+)', aur extra ')' (depth < 0) detect karke error deta hai.

        } else {
            throw std::runtime_error(std::string("Lexical Error: Invalid character '") + s[i] + "'");
        }
        // [Hinglish] Agar koi unknown symbol (jaise 'a', '@', '$') mile toh Lexical Error throw hota hai.
    }
    if (tok.empty()) throw std::runtime_error("Syntax Error: Empty input expression");
    if (needOpnd) throw std::runtime_error(prevLP ? "Syntax Error: Unbalanced parentheses: unclosed '('" : "Syntax Error: Missing operand at end");
    if (depth > 0) throw std::runtime_error("Syntax Error: Unbalanced parentheses: missing ')'");
    return tok;
    // [Hinglish] Loop ke end mein verify karta hai ki input empty na ho, end mein operator adhoora na ho, aur saare '(' close hue hon.
}

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m);
double evaluateTwoStack(const std::string& expr, EvalMetrics& m);
}  // namespace calc
#endif
