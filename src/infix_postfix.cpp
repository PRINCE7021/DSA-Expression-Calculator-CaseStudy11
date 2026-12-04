#include "evaluator.hpp"

#include <algorithm>
#include <chrono>
#include <stack>
#include <string>
#include <vector>

namespace calc {

double evaluateInfixPostfixTokens(const std::vector<Token>& tokens, EvalMetrics& metrics) {
    if (tokens.empty()) {
        throw SyntaxError("Empty token stream");
    }

    auto algo_start = std::chrono::high_resolution_clock::now();

    std::vector<Token> postfix;
    postfix.reserve(tokens.size());
    std::stack<Token> opStack;

    std::size_t max_op_stack = 0;
    std::size_t max_val_stack = 0;
    std::size_t peak_elements = 0;
    std::size_t peak_bytes = 0;

    auto update_phase1_mem = [&]() {
        if (opStack.size() > max_op_stack) {
            max_op_stack = opStack.size();
        }
        std::size_t cur_elems = postfix.size() + opStack.size();
        std::size_t cur_bytes = postfix.size() * sizeof(Token) + opStack.size() * sizeof(Token);
        if (cur_elems > peak_elements) {
            peak_elements = cur_elems;
        }
        if (cur_bytes > peak_bytes) {
            peak_bytes = cur_bytes;
        }
    };

    // Phase 1: Shunting Yard conversion from Infix to Postfix (RPN).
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
                postfix.push_back(tok);
                expectOperand = false;
                prevWasLParen = false;
                prevWasOp = false;
                update_phase1_mem();
                break;
            }

            case TokenType::LPAREN: {
                if (!expectOperand) {
                    throw SyntaxError("Missing operator before '(' at position " +
                                      std::to_string(tok.pos));
                }
                opStack.push(tok);
                expectOperand = true;
                prevWasLParen = true;
                prevWasOp = false;
                update_phase1_mem();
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
                while (!opStack.empty()) {
                    if (opStack.top().type == TokenType::LPAREN) {
                        opStack.pop();
                        foundLParen = true;
                        break;
                    }
                    postfix.push_back(opStack.top());
                    opStack.pop();
                    update_phase1_mem();
                }
                if (!foundLParen) {
                    throw SyntaxError("Unbalanced parentheses: unexpected ')' at position " +
                                      std::to_string(tok.pos));
                }
                expectOperand = false;
                prevWasLParen = false;
                prevWasOp = false;
                update_phase1_mem();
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

                while (!opStack.empty() && opStack.top().type == TokenType::OPERATOR) {
                    char topOp = opStack.top().op;
                    int pTop = precedence(topOp);
                    int pCur = precedence(tok.op);
                    if (pTop > pCur || (pTop == pCur && isLeftAssociative(tok.op))) {
                        postfix.push_back(opStack.top());
                        opStack.pop();
                        update_phase1_mem();
                    } else {
                        break;
                    }
                }
                opStack.push(tok);
                expectOperand = true;
                prevWasLParen = false;
                prevWasOp = true;
                update_phase1_mem();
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

    while (!opStack.empty()) {
        if (opStack.top().type == TokenType::LPAREN) {
            throw SyntaxError("Unbalanced parentheses: missing closing ')'");
        }
        postfix.push_back(opStack.top());
        opStack.pop();
        update_phase1_mem();
    }

    // Phase 2: Evaluate the Postfix expression using a value stack.
    std::stack<double> evalStack;
    auto update_phase2_mem = [&]() {
        if (evalStack.size() > max_val_stack) {
            max_val_stack = evalStack.size();
        }
        std::size_t cur_elems = postfix.size() + evalStack.size();
        std::size_t cur_bytes = postfix.size() * sizeof(Token) + evalStack.size() * sizeof(double);
        if (cur_elems > peak_elements) {
            peak_elements = cur_elems;
        }
        if (cur_bytes > peak_bytes) {
            peak_bytes = cur_bytes;
        }
    };

    for (std::size_t i = 0; i < postfix.size(); ++i) {
        const Token& tok = postfix[i];
        if (tok.type == TokenType::NUMBER) {
            evalStack.push(tok.value);
            update_phase2_mem();
        } else if (tok.type == TokenType::OPERATOR) {
            if (evalStack.size() < 2) {
                throw SyntaxError("Malformed postfix expression: insufficient operands");
            }
            double rhs = evalStack.top();
            evalStack.pop();
            double lhs = evalStack.top();
            evalStack.pop();
            double res = applyOperator(lhs, rhs, tok.op);
            evalStack.push(res);
            update_phase2_mem();
        } else {
            throw SyntaxError("Unexpected token in postfix stream");
        }
    }

    if (evalStack.size() != 1) {
        throw SyntaxError("Malformed expression: leftover values on evaluation stack");
    }

    double final_result = evalStack.top();
    auto algo_end = std::chrono::high_resolution_clock::now();

    metrics.algo_time_us =
        std::chrono::duration<double, std::micro>(algo_end - algo_start).count();
    metrics.token_count = tokens.size();
    metrics.max_op_stack = max_op_stack;
    metrics.max_val_stack = max_val_stack;
    metrics.postfix_size = postfix.size();
    metrics.peak_aux_elements = peak_elements;
    metrics.peak_aux_bytes = peak_bytes;

    return final_result;
}

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& metrics) {
    auto total_start = std::chrono::high_resolution_clock::now();
    std::vector<Token> tokens = tokenize(expr);
    double result = evaluateInfixPostfixTokens(tokens, metrics);
    auto total_end = std::chrono::high_resolution_clock::now();
    metrics.total_time_us =
        std::chrono::duration<double, std::micro>(total_end - total_start).count();
    return result;
}

}  // namespace calc
