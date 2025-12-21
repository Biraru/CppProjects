#include <iostream>
#include <vector>
#include <string>

bool checkIfOperator(const std::string& s) {
    if (s.length() != 1) return false;
    const char c = s[0];
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')');
}

int calculate(const int num1, const int num2, const char op) {
    if (op == '+') return num1 + num2;
    if (op == '-') return num1 - num2;
    if (op == '*') return num1 * num2;
    if (op == '/') return (num2 != 0) ? num1 / num2 : 0;
    return 0;
}

void calculateOperator(std::vector<std::string> &tokens, int &opIndex) {
    const int num1 = std::stoi(tokens[opIndex-1]);
    const int num2 = std::stoi(tokens[opIndex+1]);
    const int res = calculate(num1, num2, tokens[opIndex][0]);

    tokens[opIndex-1] = std::to_string(res);

    tokens.erase(tokens.begin() + opIndex);
    tokens.erase(tokens.begin() + opIndex);

    opIndex--;
}
void calculateParenthesis(std::vector<std::string> &tokens, const int opIndex) {
    int skipParenthesis = 0;
    int endingParenthesis = 0;

    for (int i = opIndex+1; i < tokens.size(); i++) {
        if (tokens[i] == "(") {
            skipParenthesis++;
        }
        else if (tokens[i] == ")") {
            if (skipParenthesis != 0) {
                skipParenthesis--;
            }
            else {
                endingParenthesis = i;
                break;
            }
        }
    }

    std::vector<std::string> parenthesisTokens;

    for (int i = opIndex+1; i < endingParenthesis; i++) {
        parenthesisTokens.push_back(tokens[i]);
    }

    for (int i = 0; i < parenthesisTokens.size(); i++) {
        if (parenthesisTokens[i] == "(") {
            calculateParenthesis(parenthesisTokens, i);
        }
    }

    for (int i = 0; i < parenthesisTokens.size(); i++) {
        if (parenthesisTokens[i] == "*" || parenthesisTokens[i] == "/") {
            calculateOperator(parenthesisTokens, i);
        }
    }

    int total = std::stoi(parenthesisTokens[0]);
    for (int i = 1; i < parenthesisTokens.size(); i += 2) {
        total = calculate(total, std::stoi(parenthesisTokens[i+1]), parenthesisTokens[i][0]);
    }

    parenthesisTokens[0] = std::to_string(total);
    parenthesisTokens.resize(1);

    tokens[endingParenthesis] = parenthesisTokens[0];

    tokens.erase(tokens.begin() + opIndex, tokens.begin() + endingParenthesis);
}

int main() {
    std::cout << "Welcome to the Calculator!" << std::endl;
    std::cout << "Enter equation (e.g. 10+5-2): ";
    std::string equation;
    std::getline(std::cin, equation);

    std::vector<std::string> tokens;
    std::string buffer = "";

    for (const char c : equation) {
        if (isspace(c)) continue;
        if (checkIfOperator(std::string(1, c))) {
            if (!buffer.empty()) tokens.push_back(buffer);
            tokens.push_back(std::string(1, c));
            buffer = "";
        } else {
            buffer += c;
        }
    }
    if (!buffer.empty()) tokens.push_back(buffer);

    for (int i = 0; i < tokens.size(); i++) {
        if (tokens[i] == "(") {
            calculateParenthesis(tokens, i);
        }
    }

    for (int i = 0; i < tokens.size(); i++) {
        if (tokens[i] == "*" || tokens[i] == "/") {
            calculateOperator(tokens, i);
        }
    }

    int total = std::stoi(tokens[0]);
    for (int i = 1; i < tokens.size(); i += 2) {
        total = calculate(total, std::stoi(tokens[i+1]), tokens[i][0]);
    }

    std::cout << "Result: " << total << std::endl;

    return 0;
}