#pragma once

#include "token.h"
#include <string>
#include <vector>

class Tokenizer {
    std::string expression;
    std::vector<Token> tokens;
    size_t pos;

    void tokenize();
    void skipSpaces();
    Token readNumber();
    Token readOperator();

public:
    Tokenizer(const std::string& expr);
    const std::vector<Token>& getTokens() const;
};