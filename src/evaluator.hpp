#ifndef EVALUATOR_HPP
#define EVALUATOR_HPP

#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

namespace calc {

// Token categories produced by the lexical analyzer.
enum class TokenType {
    NUMBER,
    OPERATOR,
    LPAREN,
    RPAREN
};

struct Token {
    TokenType type;
    double value;      // Valid when type == NUMBER
    char op;           // Valid when type == OPERATOR ('+', '-', '*', '/')
    std::size_t pos;   // 0-based character index in input string

    Token() : type(TokenType::NUMBER), value(0.0), op('\0'), pos(0) {}
    Token(TokenType t, double v, char o, std::size_t p)
        : type(t), value(v), op(o), pos(p) {}
};

// Custom exception hierarchy for explicit error reporting.
class ExpressionError : public std::runtime_error {
public:
    explicit ExpressionError(const std::string& msg)
        : std::runtime_error(msg) {}
};

class LexicalError : public ExpressionError {
public:
    explicit LexicalError(const std::string& msg)
        : ExpressionError("Lexical Error: " + msg) {}
};

class SyntaxError : public ExpressionError {
public:
    explicit SyntaxError(const std::string& msg)
        : ExpressionError("Syntax Error: " + msg) {}
};

class MathError : public ExpressionError {
public:
    explicit MathError(const std::string& msg)
        : ExpressionError("Math Error: " + msg) {}
};

// Per-execution performance and auxiliary memory instrumentation.
struct EvalMetrics {
    double total_time_us;           // End-to-end time (tokenize + evaluate)
    double algo_time_us;            // Core algorithm time (on pre-tokenized input)
    std::size_t token_count;        // Total tokens in expression
    std::size_t peak_aux_elements;  // Peak auxiliary container elements
    std::size_t peak_aux_bytes;     // Estimated peak auxiliary bytes
    std::size_t max_op_stack;       // Max operator stack depth
    std::size_t max_val_stack;      // Max value stack depth
    std::size_t postfix_size;       // Intermediate postfix vector length (0 for Approach 2)

    EvalMetrics()
        : total_time_us(0.0),
          algo_time_us(0.0),
          token_count(0),
          peak_aux_elements(0),
          peak_aux_bytes(0),
          max_op_stack(0),
          max_val_stack(0),
          postfix_size(0) {}
};

// Operator precedence table: '*' and '/' bind tighter than '+' and '-'.
inline int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        default:
            return 0;
    }
}

inline bool isSupportedOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

// Left-to-right associativity for all four binary arithmetic operators.
inline bool isLeftAssociative(char /*op*/) {
    return true;
}

// Execute a single binary operation with explicit division-by-zero protection.
inline double applyOperator(double lhs, double rhs, char op) {
    switch (op) {
        case '+':
            return lhs + rhs;
        case '-':
            return lhs - rhs;
        case '*':
            return lhs * rhs;
        case '/':
            if (rhs == 0.0 || std::fabs(rhs) < 1e-12) {
                throw MathError("Division by zero (or near-zero denominator < 1e-12)");
            }
            return lhs / rhs;
        default:
            throw SyntaxError(std::string("Unsupported operator '") + op + "'");
    }
}

// Lexical analyzer: converts an infix string into a sequence of validated tokens.
inline std::vector<Token> tokenize(const std::string& expr) {
    std::vector<Token> tokens;
    const std::size_t n = expr.size();
    std::size_t i = 0;

    while (i < n) {
        unsigned char uch = static_cast<unsigned char>(expr[i]);
        if (std::isspace(uch)) {
            ++i;
            continue;
        }

        if (std::isdigit(uch) || expr[i] == '.') {
            std::size_t start = i;
            bool seen_digit = false;
            bool seen_dot = false;

            while (i < n) {
                unsigned char c = static_cast<unsigned char>(expr[i]);
                if (std::isdigit(c)) {
                    seen_digit = true;
                    ++i;
                } else if (expr[i] == '.') {
                    if (seen_dot) {
                        throw LexicalError("Malformed number with multiple decimal points at position " +
                                           std::to_string(i));
                    }
                    seen_dot = true;
                    ++i;
                } else {
                    break;
                }
            }

            if (!seen_digit) {
                throw LexicalError("Standalone decimal point '.' at position " + std::to_string(start));
            }
            if (expr[i - 1] == '.') {
                throw LexicalError("Trailing decimal point without fractional digits at position " +
                                   std::to_string(start));
            }

            std::string num_str = expr.substr(start, i - start);
            char* end_ptr = nullptr;
            double val = std::strtod(num_str.c_str(), &end_ptr);
            if (end_ptr == num_str.c_str() || *end_ptr != '\0') {
                throw LexicalError("Failed to parse numeric literal '" + num_str + "'");
            }
            tokens.push_back(Token(TokenType::NUMBER, val, '\0', start));
            continue;
        }

        if (isSupportedOperator(expr[i])) {
            tokens.push_back(Token(TokenType::OPERATOR, 0.0, expr[i], i));
            ++i;
            continue;
        }

        if (expr[i] == '(') {
            tokens.push_back(Token(TokenType::LPAREN, 0.0, '(', i));
            ++i;
            continue;
        }

        if (expr[i] == ')') {
            tokens.push_back(Token(TokenType::RPAREN, 0.0, ')', i));
            ++i;
            continue;
        }

        throw LexicalError(std::string("Invalid character '") + expr[i] +
                           "' at position " + std::to_string(i));
    }

    if (tokens.empty()) {
        throw SyntaxError("Empty input expression");
    }

    return tokens;
}

// Approach 1: Shunting Yard Infix-to-Postfix conversion + Postfix stack evaluation.
double evaluateInfixPostfixTokens(const std::vector<Token>& tokens, EvalMetrics& metrics);
double evaluateInfixPostfix(const std::string& expr, EvalMetrics& metrics);

// Approach 2: Dijkstra's Two-Stack direct infix evaluation.
double evaluateTwoStackTokens(const std::vector<Token>& tokens, EvalMetrics& metrics);
double evaluateTwoStack(const std::string& expr, EvalMetrics& metrics);

}  // namespace calc

#endif  // EVALUATOR_HPP
