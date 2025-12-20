#include <iostream>
#include <vector>
#include <string>

// Changed to accept string so it works with your tokens vector
bool checkIfOperator(const std::string& s) {
    if (s.length() != 1) return false;
    char c = s[0];
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

int calculate(int n1, int n2, char op) {
    if (op == '+') return n1 + n2;
    if (op == '-') return n1 - n2;
    if (op == '*') return n1 * n2;
    if (op == '/') return (n2 != 0) ? n1 / n2 : 0; // Basic divide by zero check
    return 0;
}

int main() {
    std::cout << "Welcome to the Calculator!" << std::endl;
    std::cout << "Enter equation (e.g. 10+5-2): ";
    std::string equation;
    std::cin >> equation;

    std::vector<std::string> tokens;
    std::string buffer = "";

    for (char c : equation) {
        if (checkIfOperator(std::string(1, c))) {
            if (!buffer.empty()) tokens.push_back(buffer);
            tokens.push_back(std::string(1, c));
            buffer = "";
        } else {
            buffer += c;
        }
    }
    if (!buffer.empty()) tokens.push_back(buffer);
    int total = std::stoi(tokens[0]);

    // Loop through the rest, looking for [operator, number] pairs
    for (int i = 1; i < tokens.size(); i += 2) {
        std::string opStr = tokens[i];
        int nextNum = std::stoi(tokens[i+1]);

        total = calculate(total, nextNum, opStr[0]);
    }

    std::cout << "Result: " << total << std::endl;

    return 0;
}