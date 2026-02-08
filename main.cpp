#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

#define ARR_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

// clang-format off
enum Op : int8_t { opUnknown = -1, parOpen, parClose, opPlus, opMinus, opMul, opDiv, opSin, opCos, };
const uint8_t opNameLength[]     {    1,       1 ,       1,      1,      1,     1,     3,     3    };
const char*   opNames[]          {   "(",     ")",      "+",    "-",    "*",   "/",  "sin", "cos"  };
const uint8_t opParamNum[]       {    0,       0,        2,      2,      2,     2,     1,     1    };
bool isFunction(Op op)           { return op >= opSin; }
// clang-format on

const char* isOp(const char* expression, Op op)
{
    if (strncmp(expression, opNames[op], opNameLength[op]) == 0) { // == 0 found
        const char* expressionEnd = expression + opNameLength[op];
        if (!isFunction(op))
            return expressionEnd;

        while (*expressionEnd != '\0' && !isalnum((unsigned char)*(expressionEnd))) {
            if (expressionEnd - expression == opNameLength[op])
                return expressionEnd;
            expressionEnd++;
        }
        printf("Undefuned function: %.*s", int(expressionEnd - expression), expression);
    }
    return nullptr;
}

Op getOp(const char* exp)
{
    for (int i = 0; i < ARR_SIZE(opNames); ++i)
        if (isOp(exp, (Op)i))
            return (Op)i;
    return opUnknown;
}

std::vector<std::string> shuntingYard(const std::string& expression)
{
    std::vector<std::string> output;
    std::stack<Op> ops;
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
            continue;
        }

        const Op op = getOp(ptr);
        if (op == opUnknown) {
            ptr++;
            continue;
        }

        if (op == parOpen) {
            ops.push(parOpen);

        } else if (op == parClose) {
            while (!ops.empty() && ops.top() != parOpen) {
                output.push_back(opNames[ops.top()]);
                ops.pop();
            }
            ops.pop(); // Pop "("

        } else {
            while (!ops.empty() && ops.top() != parOpen && ops.top() >= op) {
                output.push_back(opNames[ops.top()]);
                ops.pop();
            }
            ops.push(op);
        }

        ptr += opNameLength[op];
    }

    while (!ops.empty()) {
        output.push_back(opNames[ops.top()]);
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
    std::string expression("cos(1)");
    std::cout << expression << std::endl;

    auto postfixNotation = shuntingYard(expression);

    for (const auto& s : postfixNotation)
        std::cout << s << " ";
    std::cout << std::endl;

    std::cout << solveRPN(postfixNotation) << std::endl;
}
