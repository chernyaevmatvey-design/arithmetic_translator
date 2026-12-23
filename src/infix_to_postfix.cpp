#include "infix_to_postfix.h"
#include <stdexcept>
#include "my_stack.h"

InfixToPostfix::InfixToPostfix(const std::vector<Token>& tokens) : infix(tokens) {
    convert();
}

int InfixToPostfix::getPriority(TokenType type) const {
    switch (type) {
    case TokenType::Plus:
    case TokenType::Minus:
        return 1;
    case TokenType::Mult:
    case TokenType::Div:
        return 2;
    case TokenType::Pow:
        return 3;
    case TokenType::UnarMinus:
        return 4;
    default:
        return 0;
    }
}

bool InfixToPostfix::isRightAssociative(TokenType type) const {
    return type == TokenType::Pow || type == TokenType::UnarMinus;
}

void InfixToPostfix::convert() {
    MyStack<Token> opStack;

    for (const auto& token : infix) {
        switch (token.type) {
        case TokenType::Number:
            postfix.push_back(token);
            break;

        case TokenType::UnarMinus:
        case TokenType::Plus:
        case TokenType::Minus:
        case TokenType::Mult:
        case TokenType::Div:
        case TokenType::Pow: {
            while (!opStack.empty() && opStack.top().type != TokenType::LParen) {
                int topPriority = getPriority(opStack.top().type);
                int currPriority = getPriority(token.type);

                bool shouldPop;
                if (isRightAssociative(token.type)) {
                    shouldPop = topPriority > currPriority;
                }
                else {
                    shouldPop = topPriority >= currPriority;
                }

                if (shouldPop) {
                    postfix.push_back(opStack.top());
                    opStack.pop();
                }
                else {
                    break;
                }
            }
            opStack.push(token);
            break;
        }

        case TokenType::LParen:
            opStack.push(token);
            break;

        case TokenType::RParen:
            while (!opStack.empty() && opStack.top().type != TokenType::LParen) {
                postfix.push_back(opStack.top());
                opStack.pop();
            }
            if (opStack.empty()) {
                throw std::runtime_error("Unbalanced parentheses");
            }
            opStack.pop();
            break;
        }
    }

    while (!opStack.empty()) {
        if (opStack.top().type == TokenType::LParen) {
            throw std::runtime_error("Unbalanced parentheses");
        }
        postfix.push_back(opStack.top());
        opStack.pop();
    }
}

const std::vector<Token>& InfixToPostfix::getPostfix() const {
    return postfix;
}