#include <iostream>
#include <vector>
#include <string>

bool checkIfOperator(const std::string& s) {
    if (s.length() != 1) return false;
    char c = s[0];
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

int calculate(int n1, int n2, char op) {
    if (op == '+') return n1 + n2;
    if (op == '-') return n1 - n2;
    if (op == '*') return n1 * n2;
    if (op == '/') return (n2 != 0) ? n1 / n2 : 0;
    return 0;
}

int main() {
    std::cout << "Welcome to the Calculator!" << std::endl;
    std::cout << "Enter equation (e.g. 10+5-2): ";
    std::string equation;
    std::getline(std::cin, equation);

    std::vector<std::string> tokens;
    std::string buffer = "";

    for (char c : equation) {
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
        if (tokens[i] == "*" || tokens[i] == "/") {
            const int n1 = std::stoi(tokens[i-1]);
            const int n2 = std::stoi(tokens[i+1]);
            const int res = calculate(n1, n2, tokens[i][0]);

            tokens[i-1] = std::to_string(res);

            tokens.erase(tokens.begin() + i);
            tokens.erase(tokens.begin() + i);

            i--;
        }
    }

    int total = std::stoi(tokens[0]);
    for (int i = 1; i < tokens.size(); i += 2) {
        total = calculate(total, std::stoi(tokens[i+1]), tokens[i][0]);
    }

    std::cout << "Result: " << total << std::endl;

    return 0;
}