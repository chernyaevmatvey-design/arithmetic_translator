#include "tokenizer.h"
#include <stdexcept>
#include <cctype>
#include <charconv>

Tokenizer::Tokenizer(const std::string& expr) : expression(expr), pos(0) {
    tokenize();
}

void Tokenizer::tokenize() {
    while (pos < expression.size()) {
        skipSpaces();
        if (pos >= expression.size()) break;

        char c = expression[pos];

        if (std::isdigit(c) || c == '.') {
            tokens.push_back(readNumber());
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^' || c == '(' || c == ')') {
            tokens.push_back(readOperator());
        }
        else {
            throw std::runtime_error("Invalid character: " + std::string(1, c));
        }
    }
}

void Tokenizer::skipSpaces() {
    while (pos < expression.size() && std::isspace(expression[pos])) {
        pos++;
    }
}

Token Tokenizer::readNumber() {
    std::string numStr;
    bool hasDot = false;

    while (pos < expression.size() && (std::isdigit(expression[pos]) || expression[pos] == '.')) {
        if (expression[pos] == '.') {
            if (hasDot) {
                throw std::runtime_error("Invalid number: multiple dots");
            }
            hasDot = true;
        }
        numStr += expression[pos];
        pos++;
    }

    double value = 0.0;
    auto result = std::from_chars(numStr.data(), numStr.data() + numStr.size(), value);

    if (result.ec != std::errc()) {
        throw std::runtime_error("Invalid number: " + numStr);
    }

    return Token(value);
}

Token Tokenizer::readOperator() {
    char c = expression[pos];
    pos++;

    if (c == '+') return Token(TokenType::Plus);
    if (c == '*') return Token(TokenType::Mult);
    if (c == '/') return Token(TokenType::Div);
    if (c == '^') return Token(TokenType::Pow);
    if (c == '(') return Token(TokenType::LParen);
    if (c == ')') return Token(TokenType::RParen);

    if (c == '-') {
        if (tokens.empty()) {
            return Token(TokenType::UnarMinus);
        }

        TokenType prevType = tokens.back().type;
        if (prevType == TokenType::Plus ||
            prevType == TokenType::Minus ||
            prevType == TokenType::Mult ||
            prevType == TokenType::Div ||
            prevType == TokenType::Pow ||
            prevType == TokenType::UnarMinus ||
            prevType == TokenType::LParen) {
            return Token(TokenType::UnarMinus);
        }

        return Token(TokenType::Minus);
    }

    throw std::runtime_error("Unknown operator");
}

const std::vector<Token>& Tokenizer::getTokens() const {
    return tokens;
}