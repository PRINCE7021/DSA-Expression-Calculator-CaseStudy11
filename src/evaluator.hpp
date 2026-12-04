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

// Precedence: * and / (2) bind tighter than + and - (1)
inline int precedence(char op) { return (op == '*' || op == '/') ? 2 : (op == '+' || op == '-') ? 1 : 0; }

// Apply binary operator; throws MathError if denominator is zero (< 1e-12)
inline double applyOperator(double a, double b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (std::fabs(b) < 1e-12) throw std::runtime_error("Math Error: Division by zero");
    return a / b;
}

// Lexical + syntax validator: converts infix string into verified tokens
inline std::vector<Token> tokenize(const std::string& s) {
    std::vector<Token> tok;
    bool needOpnd = true, prevLP = false, prevOp = false;
    int depth = 0;
    for (std::size_t i = 0; i < s.size();) {
        unsigned char ch = static_cast<unsigned char>(s[i]);
        if (std::isspace(ch)) { ++i; continue; }                       // Skip spaces/tabs/newlines
        if (std::isdigit(ch) || s[i] == '.') {                         // Parse integer or decimal
            if (!needOpnd) throw std::runtime_error("Syntax Error: Missing operator");
            std::size_t st = i, dots = 0, digs = 0;
            while (i < s.size() && (std::isdigit(static_cast<unsigned char>(s[i])) || s[i] == '.'))
                dots += (s[i] == '.'), digs += (s[i] != '.'), ++i;
            if (!digs || dots > 1 || s[i - 1] == '.') throw std::runtime_error("Lexical Error: Invalid number");
            tok.push_back({NUMBER, std::strtod(s.substr(st, i - st).c_str(), nullptr), 0, st});
            needOpnd = prevLP = prevOp = false;
        } else if (s[i] == '+' || s[i] == '-' || s[i] == '*' || s[i] == '/') {
            if (needOpnd) throw std::runtime_error(prevOp ? "Syntax Error: Consecutive operators" : "Syntax Error: Missing operand");
            tok.push_back({OPERATOR, 0, s[i], i});
            needOpnd = prevOp = true; prevLP = false; ++i;
        } else if (s[i] == '(') {
            if (!needOpnd) throw std::runtime_error("Syntax Error: Missing operator before '('");
            tok.push_back({LPAREN, 0, '(', i});
            needOpnd = prevLP = true; prevOp = false; ++depth; ++i;
        } else if (s[i] == ')') {
            if (prevLP) throw std::runtime_error("Syntax Error: Empty parentheses '()'");
            if (needOpnd) throw std::runtime_error("Syntax Error: Missing operand before ')'");
            if (--depth < 0) throw std::runtime_error("Syntax Error: Unbalanced parentheses: extra ')'");
            tok.push_back({RPAREN, 0, ')', i});
            needOpnd = prevLP = prevOp = false; ++i;
        } else {
            throw std::runtime_error(std::string("Lexical Error: Invalid character '") + s[i] + "'");
        }
    }
    if (tok.empty()) throw std::runtime_error("Syntax Error: Empty input expression");
    if (needOpnd) throw std::runtime_error(prevLP ? "Syntax Error: Unbalanced parentheses: unclosed '('" : "Syntax Error: Missing operand at end");
    if (depth > 0) throw std::runtime_error("Syntax Error: Unbalanced parentheses: missing ')'");
    return tok;
}

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m);
double evaluateTwoStack(const std::string& expr, EvalMetrics& m);
}  // namespace calc
#endif
