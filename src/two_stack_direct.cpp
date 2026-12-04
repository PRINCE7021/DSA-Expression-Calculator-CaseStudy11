#include "evaluator.hpp"

#include <chrono>
#include <stack>
#include <string>
#include <vector>

namespace calc {

double evaluateTwoStackTokens(const std::vector<Token>& tokens, EvalMetrics& metrics) {
    if (tokens.empty()) {
        throw SyntaxError("Empty token stream");
    }

    auto algo_start = std::chrono::high_resolution_clock::now();

    std::stack<double> values;
    std::stack<char> operators;

    std::size_t max_val_stack = 0;
    std::size_t max_op_stack = 0;
    std::size_t peak_elements = 0;
    std::size_t peak_bytes = 0;

    auto update_mem = [&]() {
        if (values.size() > max_val_stack) {
            max_val_stack = values.size();
        }
        if (operators.size() > max_op_stack) {
            max_op_stack = operators.size();
        }
        std::size_t cur_elems = values.size() + operators.size();
        std::size_t cur_bytes = values.size() * sizeof(double) + operators.size() * sizeof(char);
        if (cur_elems > peak_elements) {
            peak_elements = cur_elems;
        }
        if (cur_bytes > peak_bytes) {
            peak_bytes = cur_bytes;
        }
    };

    auto reduceTop = [&]() {
        if (operators.empty() || values.size() < 2) {
            throw SyntaxError("Malformed expression during two-stack reduction");
        }
        char op = operators.top();
        operators.pop();
        double rhs = values.top();
        values.pop();
        double lhs = values.top();
        values.pop();
        values.push(applyOperator(lhs, rhs, op));
        update_mem();
    };

    bool expectOperand = true;
    bool prevWasLParen = false;
    bool prevWasOp = false;

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const Token& tok = tokens[i];

        switch (tok.type) {
            case TokenType::NUMBER: {
                if (!expectOperand) {
                    throw SyntaxError("Missing operator before number at position " +
                                      std::to_string(tok.pos));
                }
                values.push(tok.value);
                expectOperand = false;
                prevWasLParen = false;
                prevWasOp = false;
                update_mem();
                break;
            }

            case TokenType::LPAREN: {
                if (!expectOperand) {
                    throw SyntaxError("Missing operator before '(' at position " +
                                      std::to_string(tok.pos));
                }
                operators.push('(');
                expectOperand = true;
                prevWasLParen = true;
                prevWasOp = false;
                update_mem();
                break;
            }

            case TokenType::RPAREN: {
                if (prevWasLParen) {
                    throw SyntaxError("Empty parentheses '()' at position " +
                                      std::to_string(tok.pos));
                }
                if (expectOperand) {
                    throw SyntaxError("Missing operand before ')' at position " +
                                      std::to_string(tok.pos));
                }
                bool foundLParen = false;
                while (!operators.empty()) {
                    if (operators.top() == '(') {
                        operators.pop();
                        foundLParen = true;
                        break;
                    }
                    reduceTop();
                }
                if (!foundLParen) {
                    throw SyntaxError("Unbalanced parentheses: unexpected ')' at position " +
                                      std::to_string(tok.pos));
                }
                expectOperand = false;
                prevWasLParen = false;
                prevWasOp = false;
                update_mem();
                break;
            }

            case TokenType::OPERATOR: {
                if (expectOperand) {
                    if (prevWasOp) {
                        throw SyntaxError(std::string("Consecutive operators before '") + tok.op +
                                          "' at position " + std::to_string(tok.pos));
                    }
                    throw SyntaxError(std::string("Missing operand before operator '") + tok.op +
                                      "' at position " + std::to_string(tok.pos));
                }

                while (!operators.empty() && operators.top() != '(') {
                    char topOp = operators.top();
                    int pTop = precedence(topOp);
                    int pCur = precedence(tok.op);
                    if (pTop > pCur || (pTop == pCur && isLeftAssociative(tok.op))) {
                        reduceTop();
                    } else {
                        break;
                    }
                }
                operators.push(tok.op);
                expectOperand = true;
                prevWasLParen = false;
                prevWasOp = true;
                update_mem();
                break;
            }
        }
    }

    if (expectOperand) {
        if (prevWasLParen) {
            throw SyntaxError("Unbalanced parentheses: unclosed '(' at end of expression");
        }
        throw SyntaxError("Missing operand at end of expression");
    }

    while (!operators.empty()) {
        if (operators.top() == '(') {
            throw SyntaxError("Unbalanced parentheses: missing closing ')'");
        }
        reduceTop();
    }

    if (values.size() != 1) {
        throw SyntaxError("Malformed expression: leftover values on value stack");
    }

    double final_result = values.top();
    auto algo_end = std::chrono::high_resolution_clock::now();

    metrics.algo_time_us =
        std::chrono::duration<double, std::micro>(algo_end - algo_start).count();
    metrics.token_count = tokens.size();
    metrics.max_op_stack = max_op_stack;
    metrics.max_val_stack = max_val_stack;
    metrics.postfix_size = 0;
    metrics.peak_aux_elements = peak_elements;
    metrics.peak_aux_bytes = peak_bytes;

    return final_result;
}

double evaluateTwoStack(const std::string& expr, EvalMetrics& metrics) {
    auto total_start = std::chrono::high_resolution_clock::now();
    std::vector<Token> tokens = tokenize(expr);
    double result = evaluateTwoStackTokens(tokens, metrics);
    auto total_end = std::chrono::high_resolution_clock::now();
    metrics.total_time_us =
        std::chrono::duration<double, std::micro>(total_end - total_start).count();
    return result;
}

}  // namespace calc
