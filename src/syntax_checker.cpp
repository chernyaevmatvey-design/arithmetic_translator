#include "syntax_checker.h"
#include <stdexcept>

SyntaxChecker::SyntaxChecker(const std::vector<Token>& tokens) : tokens(tokens) {}

bool isBinaryOp(TokenType t) {
    return t == TokenType::Plus || t == TokenType::Minus ||
        t == TokenType::Mult || t == TokenType::Div || t == TokenType::Pow;
}

bool isOperand(TokenType t) {
    return t == TokenType::Number || t == TokenType::RParen;
}

void SyntaxChecker::check() {
    if (tokens.empty()) {
        throw std::runtime_error("Empty expression");
    }

    int paren_balance = 0;

    for (const auto& token : tokens) {
        if (token.type == TokenType::LParen) paren_balance++;
        if (token.type == TokenType::RParen) paren_balance--;
        if (paren_balance < 0) throw std::runtime_error("Unbalanced parentheses");
    }

    if (paren_balance != 0) {
        throw std::runtime_error("Unbalanced parentheses");
    }

    for (size_t i = 0; i < tokens.size(); ++i) {
        TokenType curr = tokens[i].type;
        TokenType prev = (i > 0) ? tokens[i - 1].type : TokenType::Plus;

        if (i == 0) {
            if (isBinaryOp(curr) || curr == TokenType::RParen) {
                throw std::runtime_error("Invalid start of expression");
            }
        }

        if (i == tokens.size() - 1) {
            if (isBinaryOp(curr) || curr == TokenType::UnarMinus || curr == TokenType::LParen) {
                throw std::runtime_error("Invalid end of expression");
            }
        }

        if (i > 0) {
            if (isOperand(prev) && (curr == TokenType::Number || curr == TokenType::LParen)) {
                throw std::runtime_error("Missing operator");
            }

            if (isBinaryOp(prev) && (isBinaryOp(curr) || curr == TokenType::RParen)) {
                throw std::runtime_error("Missing operand");
            }

            if (prev == TokenType::UnarMinus && (isBinaryOp(curr) || curr == TokenType::RParen)) {
                throw std::runtime_error("Invalid unary minus");
            }

            if (prev == TokenType::LParen && (isBinaryOp(curr) || curr == TokenType::RParen)) {
                throw std::runtime_error("Invalid expression inside parentheses");
            }
        }
    }
}