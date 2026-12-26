#pragma once
#include "token.h"
#include <string>
#include <vector>

enum class LexerState {
    START,
    INT,
    FRAC_START,
    FRAC,
    ERROR
};

class Tokenizer {
    std::string expression;
    std::vector<Token> tokens;
    size_t pos;
    LexerState state;

    void transition(char c);
    void flushNumber(const std::string& buf);

    static bool isDigit(char c) { return c >= '0' && c <= '9'; }
    static bool isSpace(char c) { return c == ' ' || c == '\t'; }
    static bool isOperator(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/' ||
            c == '^' || c == '(' || c == ')';
    }
    static bool isDelimiter(char c) { return isSpace(c) || isOperator(c); }

public:
    Tokenizer(const std::string& expr);
    const std::vector<Token>& getTokens() const;
    LexerState getState() const { return state; }
};