#ifndef EVALUATOR_HPP                                    // Header guard shuru — double include roko
#define EVALUATOR_HPP                                    // EVALUATOR_HPP macro define karo
#include <cctype>                                        // isdigit aur isspace checks ke liye
#include <cmath>                                         // fabs float comparison ke liye
#include <cstdlib>                                       // strtod se string to double convert hoga
#include <stdexcept>                                     // runtime_error exceptions throw karne ke liye
#include <string>                                        // std::string input expressions ke liye
#include <vector>                                        // Dynamic token list store karne ke liye

namespace calc {                                         // Calculator code calc namespace mein rakho
enum TokenType { NUMBER, OPERATOR, LPAREN, RPAREN };     // Expression ke 4 token types define karo
struct Token { TokenType type; double value; char op; std::size_t pos; }; // Har token ka type, value, op aur index
struct EvalMetrics { double total_time_us = 0, algo_time_us = 0; std::size_t peak_aux_elements = 0, peak_aux_bytes = 0; bool want_rpn = false; std::string rpn; }; // Timing, memory aur optional RPN metrics struct

inline int precedence(char op) {                         // Operator priority return karne wala function
    if (op == '*' || op == '/') return 2;                // * aur / ko high priority (2)
    if (op == '+' || op == '-') return 1;                // + aur - ko low priority (1)
    return 0;                                            // '(' ya invalid op ki priority 0
}                                                        // precedence function yahan band

inline double applyOperator(double lhs, double rhs, char op) { // Do operands par operator apply karo
    if (op == '+') return lhs + rhs;                     // Addition perform karo
    if (op == '-') return lhs - rhs;                     // Subtraction (lhs - rhs) perform karo
    if (op == '*') return lhs * rhs;                     // Multiplication perform karo
    if (std::fabs(rhs) < 1e-12) throw std::runtime_error("Math Error: Division by zero"); // Div-by-zero ya <1e-12 error throw karo
    return lhs / rhs;                                    // Floating-point division return karo
}                                                        // applyOperator function yahan band

inline std::vector<Token> tokenize(const std::string& expr) { // Raw string ko clean tokens mein todo
    std::vector<Token> tokens;                           // Final tokens vector initialize karo
    bool needOp = true, prevLP = false, prevOp = false;  // Grammar flags: operand chahiye ya syntax check
    int depth = 0;                                       // Open parentheses ka nesting depth count
    for (std::size_t i = 0; i < expr.size();) {          // Poori string left-to-right scan karo
        unsigned char ch = static_cast<unsigned char>(expr[i]); // Safe unsigned char cast for cctype
        if (std::isspace(ch)) { ++i; continue; }         // Spaces aur tabs skip karo
        if (std::isdigit(ch) || expr[i] == '.') {        // Number ya decimal point mila
            if (!needOp) throw std::runtime_error("Syntax Error: Missing operator"); // Bina operator ke number aaya toh error
            std::size_t st = i, dots = 0, digs = 0;      // Number start index, dot aur digit count
            while (i < expr.size() && (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.')) // Poora multi-digit/float number padho
                dots += (expr[i] == '.'), digs += (expr[i] != '.'), ++i; // Dots aur digits count karke aage badho
            if (!digs || dots > 1 || expr[i - 1] == '.') throw std::runtime_error("Lexical Error: Invalid number"); // Galat decimal format reject karo
            tokens.push_back({NUMBER, std::strtod(expr.substr(st, i - st).c_str(), nullptr), 0, st}); // Number token push karo
            needOp = prevLP = prevOp = false;            // Number ke baad ab operator chahiye
        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/') { // Binary operator mila
            if (needOp) throw std::runtime_error(prevOp ? "Syntax Error: Consecutive operators" : "Syntax Error: Missing operand"); // Consecutive ya missing operand pakdo
            tokens.push_back({OPERATOR, 0, expr[i], i}); // Operator token push karo
            needOp = prevOp = true; prevLP = false; ++i; // Operator ke baad naya operand chahiye
        } else if (expr[i] == '(') {                     // Opening bracket '(' mila
            if (!needOp) throw std::runtime_error("Syntax Error: Missing operator before '('"); // Number ke turant baad '(' roko
            tokens.push_back({LPAREN, 0, '(', i});       // LPAREN token push karo
            needOp = prevLP = true; prevOp = false; ++depth; ++i; // Bracket depth +1 aur operand expected
        } else if (expr[i] == ')') {                     // Closing bracket ')' mila
            if (prevLP) throw std::runtime_error("Syntax Error: Empty parentheses '()'"); // Khali '()' error throw karo
            if (needOp) throw std::runtime_error("Syntax Error: Missing operand before ')'"); // ')' se pehle adhoora op pakdo
            if (--depth < 0) throw std::runtime_error("Syntax Error: Unbalanced parentheses: extra ')'"); // Extra ')' check karo
            tokens.push_back({RPAREN, 0, ')', i});       // RPAREN token push karo
            needOp = prevLP = prevOp = false; ++i;       // ')' ke baad operator aana chahiye
        } else {                                         // Koi unrecognized character mila
            throw std::runtime_error(std::string("Lexical Error: Invalid character '") + expr[i] + "'"); // Invalid character error throw karo
        }                                                // Token branch block band
    }                                                    // Scanning loop yahan khatam
    if (tokens.empty()) throw std::runtime_error("Syntax Error: Empty input expression"); // Khali input expression reject karo
    if (needOp) throw std::runtime_error(prevLP ? "Syntax Error: Unbalanced parentheses: unclosed '('" : "Syntax Error: Missing operand at end"); // Adhoori expression end par pakdo
    if (depth > 0) throw std::runtime_error("Syntax Error: Unbalanced parentheses: missing ')'"); // Unclosed '(' check karo
    return tokens;                                       // Validated tokens vector return karo
}                                                        // tokenize function yahan band

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m); // Approach 1 function declaration
double evaluateTwoStack(const std::string& expr, EvalMetrics& m);     // Approach 2 function declaration
}                                                        // calc namespace yahan band
#endif                                                   // Header guard end
