#include "syntax_checker.h"
#include <stdexcept>

SyntaxChecker::SyntaxChecker(std::vector<Token>& tokens)
    : tokens(tokens), state(ParserState::START), paren_count(0)
{
}

void SyntaxChecker::check() {
    if (tokens.empty()) {
        throw std::runtime_error("Empty expression");
    }

    for (const Token& t : tokens) {
        transition(t);
        if (state == ParserState::ERROR) {
            break;
        }
    }

    bool accepting = (state == ParserState::AFTER_OPERAND ||
        state == ParserState::AFTER_RPAREN);
    if (!accepting) {
        throw std::runtime_error("Invalid end of expression");
    }
    if (paren_count != 0) {
        throw std::runtime_error("Unbalanced parentheses");
    }
}

void SyntaxChecker::transition(const Token& t) {
    switch (state) {
    case ParserState::START:
        if (t.type == TokenType::Number) {
            state = ParserState::AFTER_OPERAND;
        }
        else if (t.type == TokenType::LParen) {
            paren_count++;
        }
        else if (t.type == TokenType::Minus) {
            const_cast<Token&>(t).type = TokenType::UnarMinus;
            state = ParserState::AFTER_UNARY_OP;
        }
        else {
            state = ParserState::ERROR;
            throw std::runtime_error("Invalid start of expression");
        }
        break;

    case ParserState::AFTER_OPERAND:
        if (t.type == TokenType::Plus || t.type == TokenType::Minus ||
            t.type == TokenType::Mult || t.type == TokenType::Div ||
            t.type == TokenType::Pow) {
            state = ParserState::AFTER_OPERATOR;
        }
        else if (t.type == TokenType::RParen) {
            if (paren_count <= 0) {
                state = ParserState::ERROR;
                throw std::runtime_error("Unbalanced parentheses");
            }
            paren_count--;
            state = ParserState::AFTER_RPAREN;
        }
        else {
            state = ParserState::ERROR;
            throw std::runtime_error("Missing operator");
        }
        break;

    case ParserState::AFTER_RPAREN:
        if (t.type == TokenType::Plus || t.type == TokenType::Minus ||
            t.type == TokenType::Mult || t.type == TokenType::Div ||
            t.type == TokenType::Pow) {
            state = ParserState::AFTER_OPERATOR;
        }
        else if (t.type == TokenType::RParen) {
            if (paren_count <= 0) {
                state = ParserState::ERROR;
                throw std::runtime_error("Unbalanced parentheses");
            }
            paren_count--;
        }
        else {
            state = ParserState::ERROR;
            throw std::runtime_error("Missing operator");
        }
        break;

    case ParserState::AFTER_OPERATOR:
        if (t.type == TokenType::Number) {
            state = ParserState::AFTER_OPERAND;
        }
        else if (t.type == TokenType::LParen) {
            paren_count++;
            state = ParserState::START;
        }
        else if (t.type == TokenType::Minus) {
            const_cast<Token&>(t).type = TokenType::UnarMinus;
            state = ParserState::AFTER_UNARY_OP;
        }
        else {
            state = ParserState::ERROR;
            throw std::runtime_error("Missing operand");
        }
        break;

    case ParserState::AFTER_UNARY_OP:
        if (t.type == TokenType::Number) {
            state = ParserState::AFTER_OPERAND;
        }
        else if (t.type == TokenType::LParen) {
            paren_count++;
            state = ParserState::START;
        }
        else if (t.type == TokenType::Minus) {
            const_cast<Token&>(t).type = TokenType::UnarMinus;
        }
        else {
            state = ParserState::ERROR;
            throw std::runtime_error("Invalid unary minus");
        }
        break;

    case ParserState::ERROR:
        break;
    }
}