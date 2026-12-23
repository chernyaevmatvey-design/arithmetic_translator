#pragma once

#include "token.h"
#include <vector>

class Calculator {
    std::vector<Token> postfix;
    double result;

    void calculate();

public:
    Calculator(const std::vector<Token>& postfix);
    double getResult() const;
};