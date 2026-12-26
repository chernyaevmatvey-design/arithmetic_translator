#pragma once
#include "token.h"
#include <vector>

enum class ParserState {
    START,
    AFTER_OPERAND,
    AFTER_OPERATOR,
    AFTER_UNARY_OP,
    AFTER_RPAREN,
    ERROR
};

class SyntaxChecker {
    std::vector<Token>& tokens;
    ParserState state;
    int paren_count;

    void transition(const Token& t);

public:
    SyntaxChecker(std::vector<Token>& tokens);
    void check();
    ParserState getState() const { return state; }
};