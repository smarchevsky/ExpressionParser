#include <cctype>
#include <cmath>
#include <iostream>
#include <map>
#include <stack>
#include <string>
#include <vector>

std::map<std::string, int> precedence = {
    { "+", 1 }, { "-", 1 },
    { "*", 2 }, { "/", 2 },
    { "sin", 4 }, { "cos", 4 } // Functions have high precedence
};

std::vector<std::string> shuntingYard(const std::string& expression)
{
    std::vector<std::string> output;
    std::stack<std::string> ops;
    const char* ptr = expression.c_str();

    while (*ptr) {
        if (std::isspace(*ptr)) {
            ptr++;
            continue;
        }

        char* endPtr;
        std::strtod(ptr, &endPtr);
        if (ptr != endPtr) {
            output.push_back(std::string(ptr, endPtr - ptr));
            ptr = endPtr;

        } else if (std::isalpha(*ptr)) {
            // 1. Extract function name (e.g., "sin")
            std::string func;
            while (std::isalpha(*ptr))
                func += *ptr++;
            ops.push(func);

        } else {
            char c = *ptr;
            if (c == '(') {
                ops.push("(");

            } else if (c == ')') {
                while (!ops.empty() && ops.top() != "(") {
                    output.push_back(ops.top());
                    ops.pop();
                }

                ops.pop(); // Pop "("
                // 2. If the token at the top of the stack is a function, pop it
                if (!ops.empty() && std::isalpha(ops.top()[0])) {
                    output.push_back(ops.top());
                    ops.pop();
                }

            } else { // Operators +, -, *, /
                std::string op(1, c);
                while (!ops.empty() && ops.top() != "(" && precedence[ops.top()] >= precedence[op]) {
                    output.push_back(ops.top());
                    ops.pop();
                }
                ops.push(op);
            }
            ptr++;
        }
    }
    while (!ops.empty()) {
        output.push_back(ops.top());
        ops.pop();
    }
    return output;
}

double solveRPN(const std::vector<std::string>& tokens)
{
    std::stack<double> values;

    for (const std::string& token : tokens) {
        // 1. If token is a function (sin, cos)
        if (token == "sin" || token == "cos") {
            double a = values.top();
            values.pop();
            if (token == "sin")
                values.push(std::sin(a));
            if (token == "cos")
                values.push(std::cos(a));
        }
        // 2. If token is a basic operator
        else if (token == "+" || token == "-" || token == "*" || token == "/") {
            double right = values.top();
            values.pop();
            double left = values.top();
            values.pop();

            if (token == "+")
                values.push(left + right);
            else if (token == "-")
                values.push(left - right);
            else if (token == "*")
                values.push(left * right);
            else if (token == "/")
                values.push(left / right);
        }
        // 3. If token is a number
        else {
            values.push(std::stod(token));
        }
    }
    return values.top();
}

int main()
{
    std::string expression("3 + sin(3.1415926535)");
    std::cout << expression << std::endl;

    auto postfixNotation = shuntingYard(expression);
    for (const auto& s : postfixNotation)
        std::cout << s << ' ';

    std::cout << '\n'
              << solveRPN(postfixNotation) << std::endl;
}
