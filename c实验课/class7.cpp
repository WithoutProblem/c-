#include <iostream>
#include <stack>
#include <sstream>
#include <cctype>
#include <cstdlib>
#include<vector>
using namespace std;

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

int applyOp(int a, int b, char op) {
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/': return b ? a / b : INT_MAX; // 除以0时返回INT_MAX
    }
    return 0;
}

int evaluateRPN(const vector<string>& tokens) {
    std::stack<int> values;
    for (const std::string& token : tokens) {
        if (token.size() > 0) {
            if (std::isdigit(token[0]) || (token[0] == '-' && token.size() > 1)) {
                values.push(std::stoi(token));
            }
            else {
                int val2 = values.top();
                values.pop();
                int val1 = values.top();
                values.pop();
                int res = applyOp(val1, val2, token[0]);
                values.push(res);
            }
        }
    }
    return values.top();
}

int main() {
    std::string input;
    cout << "输入：";
    std::getline(std::cin, input);
    std::istringstream iss(input);
    std::vector<std::string> tokens;
    std::string token;
    while (iss >> token) {
        tokens.push_back(token);
    }

    int result = evaluateRPN(tokens);
    std::cout << "运算结果: " << result << std::endl;
    return 0;
}