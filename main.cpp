#include <deque>
#include <iostream>
#include <stdint.h>
#include <string>
#include <unordered_map>
#include <vector>

// clang-format off
struct sOperator {
    uint8_t precedence;
    uint8_t arguments;
};

struct sSymbol {
    std::string symbol;
    enum class Type : uint8_t { Unknown, Numeric, Operator,
        ParenthesisOpen, ParenthesisClose }
            type = Type::Unknown;
    sOperator op;
};

// clang-format on
int main()
{

    std::unordered_map<char, sOperator> mapOps;
    mapOps['/'] = { 4, 2 };
    mapOps['*'] = { 3, 2 };
    mapOps['+'] = { 2, 2 };
    mapOps['-'] = { 1, 2 };

    std::string sExpression("2*4-3");

    std::deque<sSymbol> stkHolding;
    std::deque<sSymbol> stkOutput;

    for (const char c : sExpression) {

        if (isdigit(c)) {
            stkOutput.push_back({ std::string(1, c), sSymbol::Type::Numeric });

        } else if (c == '(') {
            stkHolding.push_front({ std::string(1, c), sSymbol::Type::ParenthesisOpen });

        } else if (c == ')') {
            while (!stkHolding.empty() && stkHolding.front().type != sSymbol::Type::ParenthesisOpen) {
                stkOutput.push_back(stkHolding.front());
                stkHolding.pop_front();
            }

            if (stkHolding.empty()) {
                std::cout << "Unexpected paranthesis" << std::endl;
                return 0;
            } else if (stkHolding.front().type == sSymbol::Type::ParenthesisOpen) {
                stkHolding.pop_front();
            }

        } else if (mapOps.contains(c)) {
            const auto& newOp = mapOps[c];

            while (!stkHolding.empty() && stkHolding.front().type != sSymbol::Type::ParenthesisOpen) {
                const auto& holdingTop = stkHolding.front();

                if (holdingTop.type == sSymbol::Type::Operator) {
                    if (holdingTop.op.precedence >= newOp.precedence) {
                        stkOutput.push_back(holdingTop);
                        stkHolding.pop_front();
                    } else
                        break;
                }
            }
            stkHolding.push_front({ std::string(1, c), sSymbol::Type::Operator, newOp });

        } else {
            std::cout << "Bad symbol: " << c << std::endl;
        }
    }

    while (!stkHolding.empty()) {
        stkOutput.push_back(stkHolding.front());
        stkHolding.pop_front();
    }

    for (auto& s : stkOutput)
        std::cout << s.symbol;
    std::cout << std::endl;

    std::deque<double> stkSolve;

    for (const auto& inst : stkOutput) {
        switch (inst.type) {

        case sSymbol::Type::Numeric: {
            stkSolve.push_front(std::stod(inst.symbol));
        } break;

        case sSymbol::Type::Operator: {
            std::vector<double> mem(inst.op.arguments);
            for (int a = 0; a < inst.op.arguments; ++a) {
                if (stkSolve.empty()) {
                    std::cout << "Bad expression" << std::endl;
                } else {
                    mem[a] = stkSolve[0];
                    stkSolve.pop_front();
                }
            }

            double result = 0;
            if (inst.op.arguments == 2) {
                if (inst.symbol[0] == '/')
                    result = mem[1] / mem[0];
                if (inst.symbol[0] == '*')
                    result = mem[1] * mem[0];
                if (inst.symbol[0] == '+')
                    result = mem[1] + mem[0];
                if (inst.symbol[0] == '-')
                    result = mem[1] - mem[0];
            }
            stkSolve.push_front(result);

        } break;

        default:
            break;
        }
    }

    std::cout << "Result: " << stkSolve[0] << std::endl;

    return 0;
}

//
//
//
//
//
//
//
