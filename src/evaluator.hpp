#ifndef EVALUATOR_HPP                                   // Header guard start: duplicate include rokne ke liye
#define EVALUATOR_HPP                                   // Macro define kar rahe hain taaki file sirf ek baar include ho

#include <cctype>                                       // isspace() aur isdigit() character checks ke liye
#include <cmath>                                        // std::fabs() floating-point absolute value nikalne ke liye
#include <cstdlib>                                      // std::strtod() string ko double number mein badalne ke liye
#include <stdexcept>                                    // std::runtime_error custom error messages throw karne ke liye
#include <string>                                       // std::string input expression store karne ke liye
#include <vector>                                       // std::vector tokens aur dynamic lists store karne ke liye

namespace calc {                                        // calc namespace: saare calculator functions ko clean scope dene ke liye

enum TokenType {                                        // Token ke 4 possible categories define kar rahe hain
    NUMBER,                                             // Numeric value (jaise 12 ya 3.5)
    OPERATOR,                                           // Arithmetic operator (+, -, *, /)
    LPAREN,                                             // Opening bracket '('
    RPAREN                                              // Closing bracket ')'
};

struct Token {                                          // Har ek parsed token ka data structure
    TokenType type;                                     // Token ki category (NUMBER / OPERATOR / LPAREN / RPAREN)
    double value;                                       // Numeric value (sirf tab valid jab type == NUMBER ho)
    char op;                                            // Operator character ('+', '-', '*', '/', '(', ')')
    std::size_t pos;                                    // Original string mein is token ka 0-based index
};

struct EvalMetrics {                                    // Har evaluation run ke performance metrics store karne ka struct
    double total_time_us = 0;                           // End-to-end time (tokenization + evaluation) microseconds mein
    double algo_time_us = 0;                            // Sirf core algorithm ka execution time microseconds mein
    std::size_t peak_aux_elements = 0;                  // Peak auxiliary memory: max containers/stack elements count
    std::size_t peak_aux_bytes = 0;                     // Peak auxiliary memory: estimated bytes usage
};

// Precedence function: batata hai kaunsa operator pehle solve hoga
inline int precedence(char op) {
    if (op == '*' || op == '/') return 2;               // '*' aur '/' ko higher priority (level 2) dete hain
    if (op == '+' || op == '-') return 1;               // '+' aur '-' ko lower priority (level 1) dete hain
    return 0;                                           // Parenthesis '(' ya unknown char ke liye lowest priority 0
}

// Binary operation apply karne wala helper (division-by-zero protection ke saath)
inline double applyOperator(double lhs, double rhs, char op) {
    if (op == '+') return lhs + rhs;                    // Addition perform karke result return kar rahe hain
    if (op == '-') return lhs - rhs;                    // Subtraction (lhs - rhs) perform kar rahe hain
    if (op == '*') return lhs * rhs;                    // Multiplication perform kar rahe hain
    if (std::fabs(rhs) < 1e-12)                         // Check: kya denominator zero ya floating-point near-zero (< 1e-12) hai?
        throw std::runtime_error("Math Error: Division by zero"); // Agar denominator zero hai toh crash ki jagah Math Error throw karo
    return lhs / rhs;                                   // Safe floating-point division perform karke return karo
}

// Tokenizer + Syntax Validator: raw string ko verified Token list mein convert karta hai
inline std::vector<Token> tokenize(const std::string& expr) {
    std::vector<Token> tokens;                          // Output vector jisme saare valid tokens store honge
    bool needOperand = true;                            // State flag: true matlab agla token number ya '(' hona chahiye
    bool prevOpenParen = false;                         // Flag: pichhla token '(' tha ya nahi (empty '()' pakadne ke liye)
    bool prevOp = false;                                // Flag: pichhla token operator tha ya nahi (consecutive '5 + * 3' pakadne ke liye)
    int parenDepth = 0;                                 // Bracket nesting depth counter: '(' par +1, ')' par -1

    for (std::size_t i = 0; i < expr.size();) {         // Poori expression string ko character-by-character scan kar rahe hain
        unsigned char ch = static_cast<unsigned char>(expr[i]); // Current char ko safe unsigned char mein cast kiya
        if (std::isspace(ch)) {                         // Agar current char space, tab ya newline hai
            ++i;                                        // Index aage badhao
            continue;                                   // Whitespace ko skip karke next character par jao
        }

        if (std::isdigit(ch) || expr[i] == '.') {       // Agar digit ya decimal point mile toh number parse karo
            if (!needOperand)                           // Agar operator expect tha par number aa gaya (jaise '5 2')
                throw std::runtime_error("Syntax Error: Missing operator"); // Missing operator ka error throw karo
            std::size_t start = i;                      // Number substring ka start index save kiya
            std::size_t dots = 0;                       // Number mein kitne decimal points '.' aaye count karne ke liye
            std::size_t digits = 0;                     // Number mein kitne digits aaye count karne ke liye
            while (i < expr.size() && (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.')) { // Jab tak digits ya '.' milte rahein
                if (expr[i] == '.') ++dots;             // Decimal point mila toh dots count +1 karo
                else ++digits;                          // Digit mila toh digits count +1 karo
                ++i;                                    // Agle character par badho
            }
            if (!digits || dots > 1 || expr[i - 1] == '.') // Agar koi digit nahi ('.'), >1 dot ('3.1.4'), ya trailing dot ('5.') ho
                throw std::runtime_error("Lexical Error: Invalid number"); // Galat number format par Lexical Error throw karo
            double val = std::strtod(expr.substr(start, i - start).c_str(), nullptr); // Substring ko double value mein convert kiya
            tokens.push_back({NUMBER, val, 0, start});  // Parsed NUMBER token ko tokens vector mein push kiya
            needOperand = false;                        // Ab agla token operator ya ')' hona chahiye
            prevOpenParen = false;                      // Pichhla token '(' nahi raha
            prevOp = false;                             // Pichhla token operator nahi raha

        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/') { // Agar binary operator mila
            if (needOperand)                            // Agar operand ki jagah seedha operator aa gaya
                throw std::runtime_error(prevOp ? "Syntax Error: Consecutive operators" : "Syntax Error: Missing operand"); // Consecutive ('5+*3') ya missing operand ('*5') error throw karo
            tokens.push_back({OPERATOR, 0, expr[i], i}); // Valid OPERATOR token vector mein push kiya
            needOperand = true;                         // Operator ke baad ab operand ('number' ya '(') zaroori hai
            prevOp = true;                              // Mark kiya ki abhi-abhi operator aaya hai
            prevOpenParen = false;                      // Pichhla token '(' nahi tha
            ++i;                                        // Next character par move karo

        } else if (expr[i] == '(') {                    // Agar opening bracket '(' mila
            if (!needOperand)                           // Agar number ya ')' ke turant baad '(' aaye (jaise '5 (2+3)')
                throw std::runtime_error("Syntax Error: Missing operator before '('"); // Implicit multiplication rokne ke liye error throw karo
            tokens.push_back({LPAREN, 0, '(', i});      // LPAREN token vector mein push kiya
            needOperand = true;                         // '(' ke andar ab operand ya ek aur '(' expect hoga
            prevOpenParen = true;                       // Mark kiya ki abhi '(' aaya hai (empty '()' check ke liye)
            prevOp = false;                             // Pichhla token operator nahi hai
            ++parenDepth;                               // Nesting depth counter 1 badhaya
            ++i;                                        // Next character par move karo

        } else if (expr[i] == ')') {                    // Agar closing bracket ')' mila
            if (prevOpenParen)                          // Agar '(' ke turant baad ')' aa gaya (jaise '()')
                throw std::runtime_error("Syntax Error: Empty parentheses '()'"); // Empty parentheses error throw karo
            if (needOperand)                            // Agar operator ke baad seedha ')' aaya (jaise '(5+)')
                throw std::runtime_error("Syntax Error: Missing operand before ')'"); // Missing operand before ')' throw karo
            if (--parenDepth < 0)                       // Depth -1 kiya; agar 0 se neeche gaya toh extra ')' hai
                throw std::runtime_error("Syntax Error: Unbalanced parentheses: extra ')'"); // Extra closing bracket error throw karo
            tokens.push_back({RPAREN, 0, ')', i});      // RPAREN token vector mein push kiya
            needOperand = false;                        // ')' ke baad ab operator ya ek aur ')' expect hoga
            prevOpenParen = false;                      // Pichhla token '(' nahi hai
            prevOp = false;                             // Pichhla token operator nahi hai
            ++i;                                        // Next character par move karo

        } else {                                        // Koi bhi unknown character (letter, symbol) milne par
            throw std::runtime_error(std::string("Lexical Error: Invalid character '") + expr[i] + "'"); // Invalid character error throw karo
        }
    }

    if (tokens.empty())                                 // Agar poori string khali ya sirf spaces thi
        throw std::runtime_error("Syntax Error: Empty input expression"); // Empty input error throw karo
    if (needOperand)                                    // Agar expression operator ya '(' par adhoora khatam hua
        throw std::runtime_error(prevOpenParen ? "Syntax Error: Unbalanced parentheses: unclosed '('" : "Syntax Error: Missing operand at end"); // Unclosed '(' ya trailing operator error throw karo
    if (parenDepth > 0)                                 // Agar saare '(' close nahi hue (depth > 0 bacha)
        throw std::runtime_error("Syntax Error: Unbalanced parentheses: missing ')'"); // Missing ')' error throw karo
    return tokens;                                      // Saare checks pass: validated token list return karo
}

double evaluateInfixPostfix(const std::string& expr, EvalMetrics& m); // Approach 1 function declaration
double evaluateTwoStack(const std::string& expr, EvalMetrics& m);     // Approach 2 function declaration

}  // namespace calc                                    // calc namespace end
#endif                                                  // Header guard end
