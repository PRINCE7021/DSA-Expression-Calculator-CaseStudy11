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

inline int precedence(char op) {
    if (op == '*' || op == '/') return 2;               // * aur / ko high priority (2)
    if (op == '+' || op == '-') return 1;               // + aur - ko low priority (1)
    return 0;
}

inline double applyOperator(double lhs, double rhs, char op) {
    if (op == '+') return lhs + rhs;
    if (op == '-') return lhs - rhs;
    if (op == '*') return lhs * rhs;
    if (std::fabs(rhs) < 1e-12) throw std::runtime_error("Math Error: Division by zero"); // Div-by-zero ya <1e-12 error throw karo
    return lhs / rhs;
}

inline std::vector<Token> tokenize(const std::string& expr) {
    std::vector<Token> tokens;
    bool needOp = true, prevLP = false, prevOp = false;
    int depth = 0;
    for (std::size_t i = 0; i < expr.size();) {
        unsigned char ch = static_cast<unsigned char>(expr[i]);
        if (std::isspace(ch)) { ++i; continue; }        // Spaces aur tabs skip karo
        if (std::isdigit(ch) || expr[i] == '.') {
            if (!needOp) throw std::runtime_error("Syntax Error: Missing operator"); // Bina op ke number error
            std::size_t st = i, dots = 0, digs = 0;
            while (i < expr.size() && (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.'))
                dots += (expr[i] == '.'), digs += (expr[i] != '.'), ++i;
            if (!digs || dots > 1 || expr[i - 1] == '.') throw std::runtime_error("Lexical Error: Invalid number"); // Galat decimal check
            tokens.push_back({NUMBER, std::strtod(expr.substr(st, i - st).c_str(), nullptr), 0, st}); // Number token push karo
            needOp = prevLP = prevOp = false;
        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/') {
            if (needOp) throw std::runtime_error(prevOp ? "Syntax Error: Consecutive operators" : "Syntax Error: Missing operand"); // Consecutive ya missing operand pakdo
            tokens.push_back({OPERATOR, 0, expr[i], i}); // Operator token push karo
            needOp = prevOp = true; prevLP = false; ++i;
        } else if (expr[i] == '(') {
            if (!needOp) throw std::runtime_error("Syntax Error: Missing operator before '('"); // Implicit mult roko
            tokens.push_back({LPAREN, 0, '(', i});
            needOp = prevLP = true; prevOp = false; ++depth; ++i; // Bracket depth +1
        } else if (expr[i] == ')') {
            if (prevLP) throw std::runtime_error("Syntax Error: Empty parentheses '()'"); // Khali () error
            if (needOp) throw std::runtime_error("Syntax Error: Missing operand before ')'");
            if (--depth < 0) throw std::runtime_error("Syntax Error: Unbalanced parentheses: extra ')'"); // Extra ')' check
            tokens.push_back({RPAREN, 0, ')', i});
            needOp = prevLP = prevOp = false; ++i;
        } else {
            throw std::runtime_error(std::string("Lexical Error: Invalid character '") + expr[i] + "'"); // Invalid char error
        }
    }
    if (tokens.empty()) throw std::runtime_error("Syntax Error: Empty input expression"); // Khali input check
    if (needOp) throw std::runtime_error(prevLP ? "Syntax Error: Unbalanced parentheses: unclosed '('" : "Syntax Error: Missing operand at end");
    if (depth > 0) throw std::runtime_error("Syntax Error: Unbalanced parentheses: missing ')'"); // Unclosed '(' check
    return tokens;
}

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m);
double evaluateTwoStack(const std::string& expr, EvalMetrics& m);
}  // namespace calc
#endif
