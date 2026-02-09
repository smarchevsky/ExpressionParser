#include <cassert>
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
// opNegate has the same char, but it will be not found because binary "-" will be found first
enum Op : int8_t { opUnknown = -1, parOpen, parClose, opPlus, opMinus, opMul, opDiv, opNegate, opSin, opCos,  };
const uint8_t opNameLength[]     {    1   ,    1    ,    1  ,    1   ,   1  ,   1  ,    1    ,   3  ,   3  ,  };
const char*   opNames[]          {   "("  ,   ")"   ,   "+" ,   "-"  ,  "*" ,  "/" ,   "-"   , "sin", "cos",  };
const uint8_t opParamNum[]       {    0   ,    0    ,    2  ,    2   ,   2  ,   2  ,    1    ,   1  ,   1  ,  };
bool isFunction(Op op)           { return op >= opSin && op <= opCos; }
// clang-format on

const char* isOp(const char* strStart, Op op)
{
    const uint8_t opNameLen = opNameLength[op];
    if (strncmp(strStart, opNames[op], opNameLen) == 0) { // == 0 found
        const char* strEnd = strStart + opNameLen;
        if (!isFunction(op))
            return strEnd;

        bool funcFound = true;
        while (isalnum((unsigned char)*(strEnd))) {
            funcFound = false;
            strEnd++;
        }

        if (funcFound)
            return strEnd;

        printf("Undefuned function: %.*s\n", int(strEnd - strStart), strStart);
        exit(0);
    }
    return nullptr;
}

Op getOp(const char* strStart)
{
    for (int i = 0; i < ARR_SIZE(opNames); ++i)
        if (isOp(strStart, (Op)i))
            return (Op)i;
    return opUnknown;
}

struct Token {
    double val;
    Op op;
    bool isOp;
    Token(double _val) { val = _val, isOp = false; }
    Token(Op _op) { op = _op, isOp = true; }
};

std::vector<Token> shuntingYard(const std::string& expression)
{
    std::vector<Token> tokens;
    if (expression.empty())
        return tokens;
    std::stack<Op> ops;
    const char* ptr = expression.c_str();
    bool expectUnaryMinus = true;

    while (*ptr) {
        if (std::isspace(*ptr)) {
            ptr++;
            continue;
        }

        if (*ptr != '-') {
            char* endPtr;
            double val = std::strtod(ptr, &endPtr);
            if (ptr != endPtr) {
                tokens.push_back(val);
                ptr = endPtr;
                expectUnaryMinus = false;
                continue;
            }
        }

        Op op = getOp(ptr);
        if (op == opUnknown) {
            ptr++;
            continue;
        }

        if (op == parOpen) {
            ops.push(parOpen);
            expectUnaryMinus = true;

        } else if (op == parClose) {
            while (!ops.empty() && ops.top() != parOpen)
                tokens.push_back(ops.top()), ops.pop();
            ops.pop();
            expectUnaryMinus = false;

        } else {
            if (op == opMinus && expectUnaryMinus)
                op = opNegate;
            while (!ops.empty() && ops.top() != parOpen && ops.top() >= op)
                tokens.push_back(ops.top()), ops.pop();

            ops.push(op);
            expectUnaryMinus = true;
        }

        ptr += opNameLength[op];
    }

    while (!ops.empty())
        tokens.push_back(ops.top()), ops.pop();

    return tokens;
}

double solveRPN(const std::vector<Token>& tokens)
{
    std::vector<double> operands;
    if (tokens.empty())
        return 0.0;

    for (const Token& token : tokens) {
        int lastOperandIndex = operands.size() - 1;
        if (token.isOp) {
            switch (token.op) {
            case opMinus: {
                assert(operands.size() >= 2);
                operands[lastOperandIndex - 1] = operands[lastOperandIndex - 1] - operands[lastOperandIndex];
                operands.pop_back();

            } break;
            case opPlus: {
                assert(operands.size() >= 2);
                operands[lastOperandIndex - 1] = operands[lastOperandIndex - 1] + operands[lastOperandIndex];
                operands.pop_back();
            } break;

            case opDiv: {
                assert(operands.size() >= 2);
                operands[lastOperandIndex - 1] = operands[lastOperandIndex - 1] / operands[lastOperandIndex];
                operands.pop_back();
            } break;

            case opMul: {
                assert(operands.size() >= 2);
                operands[lastOperandIndex - 1] = operands[lastOperandIndex - 1] * operands[lastOperandIndex];
                operands.pop_back();
            } break;

            case opSin: {
                assert(operands.size() >= 1);
                operands[lastOperandIndex] = sin(operands[lastOperandIndex]);
            } break;

            case opCos: {
                assert(operands.size() >= 1);
                operands[lastOperandIndex] = cos(operands[lastOperandIndex]);
            } break;

            case opNegate: {
                assert(operands.size() >= 1);
                operands[lastOperandIndex] = -operands[lastOperandIndex];
            } break;

            default:
                break;
            }
        } else {
            operands.push_back(token.val);
        }
    }
    return operands.back();
}

int main()
{
    std::string expression("-sin(-1)");
    std::cout << expression << std::endl;

    auto postfixNotation = shuntingYard(expression);

    for (const auto& s : postfixNotation) {
        if (s.isOp) {
            std::cout << opNames[s.op] << " ";
        } else {
            std::cout << s.val << " ";
        }
    }

    std::cout << std::endl;

    std::cout << solveRPN(postfixNotation) << std::endl;
}
