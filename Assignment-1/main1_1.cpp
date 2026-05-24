/**
 * Reads an infix expression, converts to postfix, prompts for variable values,
 * evaluates and outputs the result.
 *
 * Exit codes:
 *   0 - Success
 *   1 - Syntax error
 *   2 - Runtime error (e.g. division by zero)
 *   3 - Logical error
 *
 * All prompts/intermediate output -> stderr
 * Final postfix + result           -> stdout
 */

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>
#include <map>
#include <set>
#include <cctype>
#include <cstdlib>

 // ─────────────────────────────────────────────
 // Token types
 // ─────────────────────────────────────────────
enum class TokenType {
    NUMBER,
    VARIABLE,
    OPERATOR,
    LPAREN,   // ( [ {
    RPAREN    // ) ] }
};

struct Token {
    TokenType type;
    std::string value;
};

// ─────────────────────────────────────────────
// Helper: is character a valid operator
// ─────────────────────────────────────────────
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

bool isOpenBracket(char c) {
    return c == '(' || c == '[' || c == '{';
}

bool isCloseBracket(char c) {
    return c == ')' || c == ']' || c == '}';
}

char matchingOpen(char close) {
    if (close == ')') return '(';
    if (close == ']') return '[';
    if (close == '}') return '{';
    return '\0';
}

// ─────────────────────────────────────────────
// Tokenizer
// ─────────────────────────────────────────────
std::vector<Token> tokenize(const std::string& expr) {
    std::vector<Token> tokens;

    // Remove all whitespace first
    std::string s;
    for (char c : expr) {
        if (!isspace((unsigned char)c)) s += c;
    }

    size_t i = 0;
    while (i < s.size()) {
        char c = s[i];

        // Number (integer)
        if (isdigit((unsigned char)c)) {
            std::string num;
            while (i < s.size() && isdigit((unsigned char)s[i])) {
                num += s[i++];
            }
            tokens.push_back({ TokenType::NUMBER, num });
        }
        // Variable / identifier (C++ rules: starts with letter or _, then letter/digit/_)
        else if (isalpha((unsigned char)c) || c == '_') {
            std::string var;
            while (i < s.size() && (isalnum((unsigned char)s[i]) || s[i] == '_')) {
                var += s[i++];
            }
            tokens.push_back({ TokenType::VARIABLE, var });
        }
        // Operator
        else if (isOperator(c)) {
            tokens.push_back({ TokenType::OPERATOR, std::string(1, c) });
            ++i;
        }
        // Open bracket
        else if (isOpenBracket(c)) {
            tokens.push_back({ TokenType::LPAREN, std::string(1, c) });
            ++i;
        }
        // Close bracket
        else if (isCloseBracket(c)) {
            tokens.push_back({ TokenType::RPAREN, std::string(1, c) });
            ++i;
        }
        else {
            std::cerr << "Syntax error: unexpected character '" << c << "'" << std::endl;
            exit(1);
        }
    }

    return tokens;
}

// ─────────────────────────────────────────────
// Syntax validation
// ─────────────────────────────────────────────
void validateTokens(const std::vector<Token>& tokens) {
    if (tokens.empty()) {
        std::cerr << "Syntax error: empty expression" << std::endl;
        exit(1);
    }

    // First token must be NUMBER, VARIABLE, or LPAREN
    TokenType ft = tokens.front().type;
    if (ft != TokenType::NUMBER && ft != TokenType::VARIABLE && ft != TokenType::LPAREN) {
        std::cerr << "Syntax error: expression cannot start with '"
            << tokens.front().value << "'" << std::endl;
        exit(1);
    }

    // Last token must be NUMBER, VARIABLE, or RPAREN
    TokenType lt = tokens.back().type;
    if (lt != TokenType::NUMBER && lt != TokenType::VARIABLE && lt != TokenType::RPAREN) {
        std::cerr << "Syntax error: expression cannot end with '"
            << tokens.back().value << "'" << std::endl;
        exit(1);
    }

    // Check consecutive tokens for validity
    for (size_t i = 0; i + 1 < tokens.size(); ++i) {
        TokenType cur = tokens[i].type;
        TokenType next = tokens[i + 1].type;

        // Two operands in a row
        if ((cur == TokenType::NUMBER || cur == TokenType::VARIABLE) &&
            (next == TokenType::NUMBER || next == TokenType::VARIABLE)) {
            std::cerr << "Syntax error: missing operator between '"
                << tokens[i].value << "' and '" << tokens[i + 1].value << "'" << std::endl;
            exit(1);
        }

        // Two operators in a row
        if (cur == TokenType::OPERATOR && next == TokenType::OPERATOR) {
            std::cerr << "Syntax error: consecutive operators '"
                << tokens[i].value << "' and '" << tokens[i + 1].value << "'" << std::endl;
            exit(1);
        }

        // Operator followed by RPAREN
        if (cur == TokenType::OPERATOR && next == TokenType::RPAREN) {
            std::cerr << "Syntax error: operator '" << tokens[i].value
                << "' before closing bracket" << std::endl;
            exit(1);
        }

        // LPAREN followed by operator
        if (cur == TokenType::LPAREN && next == TokenType::OPERATOR) {
            std::cerr << "Syntax error: operator '" << tokens[i + 1].value
                << "' right after opening bracket" << std::endl;
            exit(1);
        }

        // Operand followed by LPAREN (e.g. a( )
        if ((cur == TokenType::NUMBER || cur == TokenType::VARIABLE) &&
            next == TokenType::LPAREN) {
            std::cerr << "Syntax error: missing operator before '('" << std::endl;
            exit(1);
        }

        // RPAREN followed by operand
        if (cur == TokenType::RPAREN &&
            (next == TokenType::NUMBER || next == TokenType::VARIABLE)) {
            std::cerr << "Syntax error: missing operator after closing bracket" << std::endl;
            exit(1);
        }

        // RPAREN immediately followed by LPAREN
        if (cur == TokenType::RPAREN && next == TokenType::LPAREN) {
            std::cerr << "Syntax error: missing operator between brackets" << std::endl;
            exit(1);
        }

        // Empty brackets ( )
        if (cur == TokenType::LPAREN && next == TokenType::RPAREN) {
            std::cerr << "Syntax error: empty brackets" << std::endl;
            exit(1);
        }
    }

    // Bracket matching check
    std::stack<char> bracketStack;
    for (const Token& tok : tokens) {
        if (tok.type == TokenType::LPAREN) {
            bracketStack.push(tok.value[0]);
        }
        else if (tok.type == TokenType::RPAREN) {
            if (bracketStack.empty()) {
                std::cerr << "Syntax error: unmatched closing bracket '"
                    << tok.value << "'" << std::endl;
                exit(1);
            }
            char open = bracketStack.top(); bracketStack.pop();
            if (open != matchingOpen(tok.value[0])) {
                std::cerr << "Syntax error: mismatched brackets '"
                    << open << "' and '" << tok.value << "'" << std::endl;
                exit(1);
            }
        }
    }
    if (!bracketStack.empty()) {
        std::cerr << "Syntax error: unmatched opening bracket '"
            << bracketStack.top() << "'" << std::endl;
        exit(1);
    }
}

// ─────────────────────────────────────────────
// Operator precedence
// ─────────────────────────────────────────────
int precedence(const std::string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    return 0;
}

// ─────────────────────────────────────────────
// Infix -> Postfix  (Shunting-Yard)
// ─────────────────────────────────────────────
std::vector<Token> toPostfix(const std::vector<Token>& tokens) {
    std::vector<Token> output;
    std::stack<Token> opStack;

    for (const Token& tok : tokens) {
        switch (tok.type) {

        case TokenType::NUMBER:
        case TokenType::VARIABLE:
            output.push_back(tok);
            break;

        case TokenType::OPERATOR:
            // Pop operators with >= precedence (all operators are left-associative)
            while (!opStack.empty() &&
                opStack.top().type == TokenType::OPERATOR &&
                precedence(opStack.top().value) >= precedence(tok.value)) {
                output.push_back(opStack.top());
                opStack.pop();
            }
            opStack.push(tok);
            break;

        case TokenType::LPAREN:
            opStack.push(tok);
            break;

        case TokenType::RPAREN: {
            // Pop until matching open bracket
            bool found = false;
            while (!opStack.empty()) {
                Token top = opStack.top(); opStack.pop();
                if (top.type == TokenType::LPAREN) {
                    // Verify bracket type matches
                    char open = top.value[0];
                    char close = tok.value[0];
                    if (open != matchingOpen(close)) {
                        std::cerr << "Syntax error: mismatched brackets '"
                            << open << "' and '" << close << "'" << std::endl;
                        exit(1);
                    }
                    found = true;
                    break;
                }
                output.push_back(top);
            }
            if (!found) {
                std::cerr << "Syntax error: unmatched closing bracket" << std::endl;
                exit(1);
            }
            break;
        }
        }
    }

    // Drain remaining operators
    while (!opStack.empty()) {
        Token top = opStack.top(); opStack.pop();
        if (top.type == TokenType::LPAREN || top.type == TokenType::RPAREN) {
            std::cerr << "Syntax error: unmatched bracket in expression" << std::endl;
            exit(1);
        }
        output.push_back(top);
    }

    return output;
}

// ─────────────────────────────────────────────
// Collect unique variable names (in order of appearance)
// ─────────────────────────────────────────────
std::vector<std::string> collectVariables(const std::vector<Token>& tokens) {
    std::vector<std::string> vars;
    std::set<std::string> seen;
    for (const Token& tok : tokens) {
        if (tok.type == TokenType::VARIABLE && seen.find(tok.value) == seen.end()) {
            seen.insert(tok.value);
            vars.push_back(tok.value);
        }
    }
    return vars;
}

// ─────────────────────────────────────────────
// Evaluate postfix expression
// ─────────────────────────────────────────────
double evaluatePostfix(const std::vector<Token>& postfix,
    const std::map<std::string, double>& varValues) {
    std::stack<double> evalStack;

    for (const Token& tok : postfix) {
        if (tok.type == TokenType::NUMBER) {
            evalStack.push(std::stod(tok.value));
        }
        else if (tok.type == TokenType::VARIABLE) {
            auto it = varValues.find(tok.value);
            if (it == varValues.end()) {
                std::cerr << "Runtime error: no value for variable '"
                    << tok.value << "'" << std::endl;
                exit(2);
            }
            evalStack.push(it->second);
        }
        else if (tok.type == TokenType::OPERATOR) {
            if (evalStack.size() < 2) {
                std::cerr << "Syntax error: insufficient operands for operator '"
                    << tok.value << "'" << std::endl;
                exit(1);
            }
            double b = evalStack.top(); evalStack.pop();
            double a = evalStack.top(); evalStack.pop();

            double result = 0.0;
            // improved readability (explicit blocks for clarity)
            if (tok.value == "+") { result = a + b; }
            else if (tok.value == "-") { result = a - b; }
            else if (tok.value == "*") { result = a * b; }
            else if (tok.value == "/") {
                if (b == 0.0) {
                    std::cerr << "Runtime error: division by zero" << std::endl;
                    exit(2);
                }
                result = a / b;
            }
            evalStack.push(result);
        }
    }

    if (evalStack.size() != 1) {
        std::cerr << "Logical error: malformed expression (leftover operands)" << std::endl;
        exit(3);
    }

    return evalStack.top();
}

// ─────────────────────────────────────────────
// Build postfix string for output
// (each token separated by space; no trailing space)
// ─────────────────────────────────────────────
std::string postfixString(const std::vector<Token>& postfix) {
    std::string result;
    for (size_t i = 0; i < postfix.size(); ++i) {
        if (i > 0) result += " ";
        result += postfix[i].value;
    }
    return result;
}

// ─────────────────────────────────────────────
// Main
// ─────────────────────────────────────────────
int main() {
    // Read the full infix expression line
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cerr << "Syntax error: no input provided" << std::endl;
        return 1;
    }

    // Tokenize
    std::vector<Token> tokens = tokenize(line);

    // Validate syntax
    validateTokens(tokens);

    // Convert to postfix
    std::vector<Token> postfix = toPostfix(tokens);

    if (postfix.empty()) {
        std::cerr << "Syntax error: expression produced empty postfix" << std::endl;
        return 1;
    }

    // Collect variables and prompt for values (stderr)
    std::vector<std::string> vars = collectVariables(tokens);
    std::map<std::string, double> varValues;

    for (const std::string& var : vars) {
        double val;
        std::cerr << "Enter value for " << var << ": ";
        if (!(std::cin >> val)) {
            std::cerr << "Runtime error: invalid value entered for variable '"
                << var << "'" << std::endl;
            return 2;
        }
        varValues[var] = val;
    }

    // Evaluate
    double result = evaluatePostfix(postfix, varValues);

    // Output postfix expression to stdout
    std::cout << postfixString(postfix) << std::endl;

    // Output result to stdout
    // Print as integer if it's a whole number, otherwise as double
    if (result == static_cast<long long>(result)) {
        std::cout << static_cast<long long>(result) << std::endl;
    }
    else {
        std::cout << result << std::endl;
    }

    return 0;
}