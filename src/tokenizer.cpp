#include "tokenizer.h"
#include <charconv>
#include <stdexcept>
#include <string>

Tokenizer::Tokenizer(const std::string& expr)
    : expression(expr), pos(0), state(LexerState::START)
{
    expression += ' ';

    std::string numBuf;

    while (pos < expression.size()) {
        char c = expression[pos];
        LexerState oldState = state;

        switch (state) {
        case LexerState::START:
            if (isDigit(c)) {
                numBuf.clear();
                numBuf += c;
                state = LexerState::INT;
                pos++;
            }
            else if (isDelimiter(c)) {
                if (isOperator(c)) {
                    switch (c) {
                    case '+': tokens.emplace_back(TokenType::Plus); break;
                    case '-': tokens.emplace_back(TokenType::Minus); break;
                    case '*': tokens.emplace_back(TokenType::Mult); break;
                    case '/': tokens.emplace_back(TokenType::Div); break;
                    case '^': tokens.emplace_back(TokenType::Pow); break;
                    case '(': tokens.emplace_back(TokenType::LParen); break;
                    case ')': tokens.emplace_back(TokenType::RParen); break;
                    }
                }
                pos++;
            }
            else {
                state = LexerState::ERROR;
            }
            break;

        case LexerState::INT:
            if (isDigit(c)) {
                numBuf += c;
                pos++;
            }
            else if (c == '.') {
                numBuf += c;
                state = LexerState::FRAC_START;
                pos++;
            }
            else if (isDelimiter(c)) {
                flushNumber(numBuf);
                numBuf.clear();
                state = LexerState::START;
            }
            else {
                state = LexerState::ERROR;
            }
            break;

        case LexerState::FRAC_START:
            if (isDigit(c)) {
                numBuf += c;
                state = LexerState::FRAC;
                pos++;
            }
            else {
                state = LexerState::ERROR;
            }
            break;

        case LexerState::FRAC:
            if (isDigit(c)) {
                numBuf += c;
                pos++;
            }
            else if (c == '.') {
                state = LexerState::ERROR;
            }
            else if (isDelimiter(c)) {
                flushNumber(numBuf);
                numBuf.clear();
                state = LexerState::START;
            }
            else {
                state = LexerState::ERROR;
            }
            break;

        case LexerState::ERROR:
            throw std::runtime_error("Invalid character: " + std::string(1, c));
        }

        if (state == oldState && pos < expression.size() &&
            (state == LexerState::ERROR)) {
            throw std::runtime_error("Invalid character: " + std::string(1, c));
        }
    }

    if (state == LexerState::INT || state == LexerState::FRAC) {
        flushNumber(numBuf);
        state = LexerState::START;
    }
    else if (state == LexerState::FRAC_START) {
        throw std::runtime_error("Invalid number: trailing dot");
    }
}

void Tokenizer::flushNumber(const std::string& buf) {
    double value = 0.0;
    auto res = std::from_chars(buf.data(), buf.data() + buf.size(), value);
    if (res.ec != std::errc()) {
        throw std::runtime_error("Invalid number: " + buf);
    }
    tokens.emplace_back(value);
}

const std::vector<Token>& Tokenizer::getTokens() const {
    return tokens;
}