#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>
#include <map>
#include <set>
#include <cctype>
#include <cstdlib>

enum class TypeOfToken {
    NUMBER,
    VARIABLE,
    OPERATOR,
    LPAREN,
    RPAREN
};

struct MyToken {
    TypeOfToken type;
    std::string val;
};

bool checkOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

bool openBracket(char ch) {
    return ch == '(' || ch == '[' || ch == '{';
}

bool closeBracket(char ch) {
    return ch == ')' || ch == ']' || ch == '}';
}

char getOpening(char ch) {
    if (ch == ')') return '(';
    if (ch == ']') return '[';
    if (ch == '}') return '{';
    return '\0';
}

std::vector<MyToken> makeTokens(const std::string& exp) {
    std::vector<MyToken> arr;

    std::string tempStr;
    for (char ch : exp) {
        if (!isspace((unsigned char)ch)) tempStr += ch;
    }

    size_t idx = 0;

    while (idx < tempStr.size()) {
        char ch = tempStr[idx];

        if (isdigit((unsigned char)ch)) {
            std::string numberPart;

            while (idx < tempStr.size() && isdigit((unsigned char)tempStr[idx])) {
                numberPart += tempStr[idx++];
            }

            arr.push_back({ TypeOfToken::NUMBER, numberPart });
        }

        else if (isalpha((unsigned char)ch) || ch == '_') {
            std::string variableName;

            while (idx < tempStr.size() &&
                (isalnum((unsigned char)tempStr[idx]) || tempStr[idx] == '_')) {
                variableName += tempStr[idx++];
            }

            arr.push_back({ TypeOfToken::VARIABLE, variableName });
        }

        else if (checkOperator(ch)) {
            arr.push_back({ TypeOfToken::OPERATOR, std::string(1, ch) });
            idx++;
        }

        else if (openBracket(ch)) {
            arr.push_back({ TypeOfToken::LPAREN, std::string(1, ch) });
            idx++;
        }

        else if (closeBracket(ch)) {
            arr.push_back({ TypeOfToken::RPAREN, std::string(1, ch) });
            idx++;
        }

        else {
            std::cerr << "Syntax error: unexpected character '" << ch << "'" << std::endl;
            exit(1);
        }
    }

    return arr;
}

void checkTokens(const std::vector<MyToken>& arr) {
    if (arr.empty()) {
        std::cerr << "Syntax error: empty expression" << std::endl;
        exit(1);
    }

    TypeOfToken firstType = arr.front().type;

    if (firstType != TypeOfToken::NUMBER &&
        firstType != TypeOfToken::VARIABLE &&
        firstType != TypeOfToken::LPAREN) {

        std::cerr << "Syntax error: expression cannot start with '"
            << arr.front().val << "'" << std::endl;

        exit(1);
    }

    TypeOfToken lastType = arr.back().type;

    if (lastType != TypeOfToken::NUMBER &&
        lastType != TypeOfToken::VARIABLE &&
        lastType != TypeOfToken::RPAREN) {

        std::cerr << "Syntax error: expression cannot end with '"
            << arr.back().val << "'" << std::endl;

        exit(1);
    }

    for (size_t i = 0; i + 1 < arr.size(); i++) {
        TypeOfToken current = arr[i].type;
        TypeOfToken nextOne = arr[i + 1].type;

        if ((current == TypeOfToken::NUMBER || current == TypeOfToken::VARIABLE) &&
            (nextOne == TypeOfToken::NUMBER || nextOne == TypeOfToken::VARIABLE)) {

            std::cerr << "Syntax error: missing operator between '"
                << arr[i].val << "' and '" << arr[i + 1].val << "'" << std::endl;

            exit(1);
        }

        if (current == TypeOfToken::OPERATOR &&
            nextOne == TypeOfToken::OPERATOR) {

            std::cerr << "Syntax error: consecutive operators '"
                << arr[i].val << "' and '" << arr[i + 1].val << "'" << std::endl;

            exit(1);
        }

        if (current == TypeOfToken::OPERATOR &&
            nextOne == TypeOfToken::RPAREN) {

            std::cerr << "Syntax error: operator '" << arr[i].val
                << "' before closing bracket" << std::endl;

            exit(1);
        }

        if (current == TypeOfToken::LPAREN &&
            nextOne == TypeOfToken::OPERATOR) {

            std::cerr << "Syntax error: operator '" << arr[i + 1].val
                << "' right after opening bracket" << std::endl;

            exit(1);
        }

        if ((current == TypeOfToken::NUMBER || current == TypeOfToken::VARIABLE) &&
            nextOne == TypeOfToken::LPAREN) {

            std::cerr << "Syntax error: missing operator before '('" << std::endl;
            exit(1);
        }

        if (current == TypeOfToken::RPAREN &&
            (nextOne == TypeOfToken::NUMBER || nextOne == TypeOfToken::VARIABLE)) {

            std::cerr << "Syntax error: missing operator after closing bracket" << std::endl;
            exit(1);
        }

        if (current == TypeOfToken::RPAREN &&
            nextOne == TypeOfToken::LPAREN) {

            std::cerr << "Syntax error: missing operator between brackets" << std::endl;
            exit(1);
        }

        if (current == TypeOfToken::LPAREN &&
            nextOne == TypeOfToken::RPAREN) {

            std::cerr << "Syntax error: empty brackets" << std::endl;
            exit(1);
        }
    }

    std::stack<char> st;

    for (const MyToken& t : arr) {
        if (t.type == TypeOfToken::LPAREN) {
            st.push(t.val[0]);
        }

        else if (t.type == TypeOfToken::RPAREN) {

            if (st.empty()) {
                std::cerr << "Syntax error: unmatched closing bracket '"
                    << t.val << "'" << std::endl;

                exit(1);
            }

            char topChar = st.top();
            st.pop();

            if (topChar != getOpening(t.val[0])) {
                std::cerr << "Syntax error: mismatched brackets '"
                    << topChar << "' and '" << t.val << "'" << std::endl;

                exit(1);
            }
        }
    }

    if (!st.empty()) {
        std::cerr << "Syntax error: unmatched opening bracket '"
            << st.top() << "'" << std::endl;

        exit(1);
    }
}

int getPriority(const std::string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    return 0;
}

std::vector<MyToken> convertToPostfix(const std::vector<MyToken>& arr) {
    std::vector<MyToken> ans;
    std::stack<MyToken> st;

    for (const MyToken& t : arr) {

        switch (t.type) {

        case TypeOfToken::NUMBER:
        case TypeOfToken::VARIABLE:
            ans.push_back(t);
            break;

        case TypeOfToken::OPERATOR:

            while (!st.empty() &&
                st.top().type == TypeOfToken::OPERATOR &&
                getPriority(st.top().val) >= getPriority(t.val)) {

                ans.push_back(st.top());
                st.pop();
            }

            st.push(t);
            break;

        case TypeOfToken::LPAREN:
            st.push(t);
            break;

        case TypeOfToken::RPAREN: {

            bool ok = false;

            while (!st.empty()) {

                MyToken topToken = st.top();
                st.pop();

                if (topToken.type == TypeOfToken::LPAREN) {

                    char openCh = topToken.val[0];
                    char closeCh = t.val[0];

                    if (openCh != getOpening(closeCh)) {
                        std::cerr << "Syntax error: mismatched brackets '"
                            << openCh << "' and '" << closeCh << "'" << std::endl;

                        exit(1);
                    }

                    ok = true;
                    break;
                }

                ans.push_back(topToken);
            }

            if (!ok) {
                std::cerr << "Syntax error: unmatched closing bracket" << std::endl;
                exit(1);
            }

            break;
        }

        }
    }

    while (!st.empty()) {

        MyToken topToken = st.top();
        st.pop();

        if (topToken.type == TypeOfToken::LPAREN ||
            topToken.type == TypeOfToken::RPAREN) {

            std::cerr << "Syntax error: unmatched bracket in expression" << std::endl;
            exit(1);
        }

        ans.push_back(topToken);
    }

    return ans;
}

std::vector<std::string> getVariables(const std::vector<MyToken>& arr) {
    std::vector<std::string> variables;
    std::set<std::string> alreadySeen;

    for (const MyToken& t : arr) {

        if (t.type == TypeOfToken::VARIABLE &&
            alreadySeen.find(t.val) == alreadySeen.end()) {

            alreadySeen.insert(t.val);
            variables.push_back(t.val);
        }
    }

    return variables;
}

double solvePostfix(const std::vector<MyToken>& postfixArr,
    const std::map<std::string, double>& values) {

    std::stack<double> st;

    for (const MyToken& t : postfixArr) {

        if (t.type == TypeOfToken::NUMBER) {
            st.push(std::stod(t.val));
        }

        else if (t.type == TypeOfToken::VARIABLE) {

            auto itr = values.find(t.val);

            if (itr == values.end()) {
                std::cerr << "Runtime error: no value for variable '"
                    << t.val << "'" << std::endl;

                exit(2);
            }

            st.push(itr->second);
        }

        else if (t.type == TypeOfToken::OPERATOR) {

            if (st.size() < 2) {
                std::cerr << "Syntax error: insufficient operands for operator '"
                    << t.val << "'" << std::endl;

                exit(1);
            }

            double second = st.top();
            st.pop();

            double first = st.top();
            st.pop();

            double answer = 0.0;

            if (t.val == "+") answer = first + second;
            else if (t.val == "-") answer = first - second;
            else if (t.val == "*") answer = first * second;

            else if (t.val == "/") {

                if (second == 0.0) {
                    std::cerr << "Runtime error: division by zero" << std::endl;
                    exit(2);
                }

                answer = first / second;
            }

            st.push(answer);
        }
    }

    if (st.size() != 1) {
        std::cerr << "Logical error: malformed expression (leftover operands)" << std::endl;
        exit(3);
    }

    return st.top();
}

std::string makePostfixString(const std::vector<MyToken>& postfixArr) {
    std::string finalAns;

    for (size_t i = 0; i < postfixArr.size(); i++) {

        if (i > 0) finalAns += " ";

        finalAns += postfixArr[i].val;
    }

    return finalAns;
}

int main() {

    std::string inputLine;

    if (!std::getline(std::cin, inputLine)) {
        std::cerr << "Syntax error: no input provided" << std::endl;
        return 1;
    }

    std::vector<MyToken> tokenList = makeTokens(inputLine);

    checkTokens(tokenList);

    std::vector<MyToken> postfixExp = convertToPostfix(tokenList);

    if (postfixExp.empty()) {
        std::cerr << "Syntax error: expression produced empty postfix" << std::endl;
        return 1;
    }

    std::vector<std::string> variableList = getVariables(tokenList);

    std::map<std::string, double> variableValues;

    for (const std::string& variable : variableList) {

        double numberValue;

        std::cerr << "Enter value for " << variable << ": ";

        if (!(std::cin >> numberValue)) {

            std::cerr << "Runtime error: invalid value entered for variable '"
                << variable << "'" << std::endl;

            return 2;
        }

        variableValues[variable] = numberValue;
    }

    double finalResult = solvePostfix(postfixExp, variableValues);

    std::cout << makePostfixString(postfixExp) << std::endl;

    if (finalResult == static_cast<long long>(finalResult)) {
        std::cout << static_cast<long long>(finalResult) << std::endl;
    }

    else {
        std::cout << finalResult << std::endl;
    }

    return 0;
}