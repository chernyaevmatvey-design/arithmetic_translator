#pragma once

#include "token.h"
#include <vector>

class SyntaxChecker {
    std::vector<Token> tokens;

public:
    SyntaxChecker(const std::vector<Token>& tokens);
    void check();
};