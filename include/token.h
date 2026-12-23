#pragma once

enum class TokenType {
    Number,
    Plus,
    Minus,
    Mult,
    Div,
    Pow,
    LParen,
    RParen,
    UnarMinus
};

struct Token {
    TokenType type;
    double value;

    Token(TokenType t) : type(t), value(0.0) {}
    Token(double v) : type(TokenType::Number), value(v) {}
};