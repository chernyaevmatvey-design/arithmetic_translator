#include "calculator.h"
#include "my_stack.h"
#include <stdexcept>
#include <cmath>

Calculator::Calculator(const std::vector<Token>& postfix) : postfix(postfix), result(0.0) {
    calculate();
}

void Calculator::calculate() {
    MyStack<double> st;

    for (const auto& token : postfix) {
        if (token.type == TokenType::Number) {
            st.push(token.value);
        }
        else if (token.type == TokenType::UnarMinus) {
            if (st.empty()) throw std::runtime_error("Invalid expression");
            double val = st.top();
            st.pop();
            st.push(-val);
        }
        else {
            if (st.size() < 2) throw std::runtime_error("Invalid expression");

            double b = st.top(); st.pop();
            double a = st.top(); st.pop();
            double res = 0.0;

            switch (token.type) {
            case TokenType::Plus:  res = a + b; break;
            case TokenType::Minus: res = a - b; break;
            case TokenType::Mult:  res = a * b; break;
            case TokenType::Div:
                if (b == 0.0) throw std::runtime_error("Division by zero");
                res = a / b;
                break;
            case TokenType::Pow:   res = std::pow(a, b); break;
            default: throw std::runtime_error("Unknown operator");
            }
            st.push(res);
        }
    }

    if (st.size() != 1) {
        throw std::runtime_error("Invalid expression");
    }

    result = st.top();
}

double Calculator::getResult() const {
    return result;
}