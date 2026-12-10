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
// jo har run ka execution time (microseconds) aur peak auxiliary memory track karte hain.

inline int precedence(char op) { return (op == '*' || op == '/') ? 2 : (op == '+' || op == '-') ? 1 : 0; }
// [Hinglish] Precedence table: '*' aur '/' ko priority 2 (high) aur '+' aur '-' ko priority 1 (low) di hai.

inline double applyOperator(double lhs, double rhs, char op) {
    if (op == '+') return lhs + rhs;
    if (op == '-') return lhs - rhs;
    if (op == '*') return lhs * rhs;
    if (std::fabs(rhs) < 1e-12) throw std::runtime_error("Math Error: Division by zero");
    return lhs / rhs;
}
// [Hinglish] Binary operation solve karta hai; '/' ke waqt agar denominator 0 ya < 1e-12 ho
// (jaise 0.1 + 0.2 - 0.3), toh crash hone ke bajaye turant Math Error throw karta hai.

inline std::vector<Token> tokenize(const std::string& expr) {
    std::vector<Token> tokens;
    bool needOperand = true, prevOpenParen = false, prevOp = false;
    int parenDepth = 0;
    for (std::size_t i = 0; i < expr.size();) {
        unsigned char ch = static_cast<unsigned char>(expr[i]);
        if (std::isspace(ch)) { ++i; continue; }
        // [Hinglish] Spaces, tabs aur newlines ko skip karte hain taaki extra whitespace se koi fark na pade.

        if (std::isdigit(ch) || expr[i] == '.') {
            if (!needOperand) throw std::runtime_error("Syntax Error: Missing operator");
            std::size_t start = i, dots = 0, digits = 0;
            while (i < expr.size() && (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.'))
                dots += (expr[i] == '.'), digits += (expr[i] != '.'), ++i;
            if (!digits || dots > 1 || expr[i - 1] == '.') throw std::runtime_error("Lexical Error: Invalid number");
            tokens.push_back({NUMBER, std::strtod(expr.substr(start, i - start).c_str(), nullptr), 0, start});
            needOperand = prevOpenParen = prevOp = false;
        // [Hinglish] Multi-digit integers aur decimal numbers read karta hai; '3.1.4' ya akela '.' aaye toh Lexical Error deta hai.

        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/') {
            if (needOperand) throw std::runtime_error(prevOp ? "Syntax Error: Consecutive operators" : "Syntax Error: Missing operand");
            tokens.push_back({OPERATOR, 0, expr[i], i});
            needOperand = prevOp = true; prevOpenParen = false; ++i;
        // [Hinglish] Operator check: agar operand ke bina operator aaye (jaise '5 + * 3' ya '* 5'), toh Syntax Error throw karta hai.

        } else if (expr[i] == '(') {
            if (!needOperand) throw std::runtime_error("Syntax Error: Missing operator before '('");
            tokens.push_back({LPAREN, 0, '(', i});
            needOperand = prevOpenParen = true; prevOp = false; ++parenDepth; ++i;
        // [Hinglish] Opening '(' par implicit multiplication ('5 (2+3)') block karta hai aur bracket depth +1 karta hai.

        } else if (expr[i] == ')') {
            if (prevOpenParen) throw std::runtime_error("Syntax Error: Empty parentheses '()'");
            if (needOperand) throw std::runtime_error("Syntax Error: Missing operand before ')'");
            if (--parenDepth < 0) throw std::runtime_error("Syntax Error: Unbalanced parentheses: extra ')'");
            tokens.push_back({RPAREN, 0, ')', i});
            needOperand = prevOpenParen = prevOp = false; ++i;
        // [Hinglish] Closing ')' par empty '()', adhoora '(5+)', aur extra ')' (depth < 0) pakad kar error throw karta hai.

        } else {
            throw std::runtime_error(std::string("Lexical Error: Invalid character '") + expr[i] + "'");
        }
        // [Hinglish] Agar koi unknown character (jaise 'a', '$', '@') mile toh Lexical Error deta hai.
    }
    if (tokens.empty()) throw std::runtime_error("Syntax Error: Empty input expression");
    if (needOperand) throw std::runtime_error(prevOpenParen ? "Syntax Error: Unbalanced parentheses: unclosed '('" : "Syntax Error: Missing operand at end");
    if (parenDepth > 0) throw std::runtime_error("Syntax Error: Unbalanced parentheses: missing ')'");
    return tokens;
    // [Hinglish] End checks: input khali na ho, last mein operator adhoora na ho, aur saare '(' close ho chuke hon.
}

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m);
double evaluateTwoStack(const std::string& expr, EvalMetrics& m);
}  // namespace calc
#endif
