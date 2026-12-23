#pragma once

#include "token.h"
#include <vector>

class InfixToPostfix {
    std::vector<Token> infix;
    std::vector<Token> postfix;

    int getPriority(TokenType type) const;
    bool isRightAssociative(TokenType type) const;
    void convert();

public:
    InfixToPostfix(const std::vector<Token>& tokens);
    const std::vector<Token>& getPostfix() const;
};