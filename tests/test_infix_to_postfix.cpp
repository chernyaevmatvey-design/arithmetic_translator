#include <gtest/gtest.h>
#include "infix_to_postfix.h"
#include "tokenizer.h"

TEST(InfixToPostfixTest, SimpleAddition) {
    Tokenizer t("2 + 3");
    InfixToPostfix converter(t.getTokens());
    auto postfix = converter.getPostfix();

    ASSERT_EQ(postfix.size(), 3);
    EXPECT_EQ(postfix[0].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[0].value, 2.0);
    EXPECT_EQ(postfix[1].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[1].value, 3.0);
    EXPECT_EQ(postfix[2].type, TokenType::Plus);
}

TEST(InfixToPostfixTest, OperatorPrecedence) {
    Tokenizer t("2 + 3 * 4");
    InfixToPostfix converter(t.getTokens());
    auto postfix = converter.getPostfix();

    ASSERT_EQ(postfix.size(), 5);
    EXPECT_EQ(postfix[0].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[0].value, 2.0);
    EXPECT_EQ(postfix[1].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[1].value, 3.0);
    EXPECT_EQ(postfix[2].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[2].value, 4.0);
    EXPECT_EQ(postfix[3].type, TokenType::Mult);
    EXPECT_EQ(postfix[4].type, TokenType::Plus);
}

TEST(InfixToPostfixTest, ParenthesesChangePrecedence) {
    Tokenizer t("(2 + 3) * 4");
    InfixToPostfix converter(t.getTokens());
    auto postfix = converter.getPostfix();

    ASSERT_EQ(postfix.size(), 5);
    EXPECT_EQ(postfix[0].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[0].value, 2.0);
    EXPECT_EQ(postfix[1].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[1].value, 3.0);
    EXPECT_EQ(postfix[2].type, TokenType::Plus);
    EXPECT_EQ(postfix[3].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[3].value, 4.0);
    EXPECT_EQ(postfix[4].type, TokenType::Mult);
}

TEST(InfixToPostfixTest, RightAssociativePower) {
    Tokenizer t("2 ^ 3 ^ 2");
    InfixToPostfix converter(t.getTokens());
    auto postfix = converter.getPostfix();

    ASSERT_EQ(postfix.size(), 5);
    EXPECT_EQ(postfix[0].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[0].value, 2.0);
    EXPECT_EQ(postfix[1].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[1].value, 3.0);
    EXPECT_EQ(postfix[2].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[2].value, 2.0);
    EXPECT_EQ(postfix[3].type, TokenType::Pow);
    EXPECT_EQ(postfix[4].type, TokenType::Pow);
}

TEST(InfixToPostfixTest, UnaryMinus) {
    Tokenizer t("-5");
    InfixToPostfix converter(t.getTokens());
    auto postfix = converter.getPostfix();

    ASSERT_EQ(postfix.size(), 2);
    EXPECT_EQ(postfix[0].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[0].value, 5.0);
    EXPECT_EQ(postfix[1].type, TokenType::UnarMinus);
}

TEST(InfixToPostfixTest, ComplexExpression) {
    Tokenizer t("(-3) * (4 + 2)");
    InfixToPostfix converter(t.getTokens());
    auto postfix = converter.getPostfix();

    ASSERT_EQ(postfix.size(), 6);
    EXPECT_EQ(postfix[0].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[0].value, 3.0);
    EXPECT_EQ(postfix[1].type, TokenType::UnarMinus);
    EXPECT_EQ(postfix[2].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[2].value, 4.0);
    EXPECT_EQ(postfix[3].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(postfix[3].value, 2.0);
    EXPECT_EQ(postfix[4].type, TokenType::Plus);
    EXPECT_EQ(postfix[5].type, TokenType::Mult);
}

TEST(InfixToPostfixTest, UnbalancedParentheses) {
    Tokenizer t("((2 + 3)");
    EXPECT_THROW(InfixToPostfix converter(t.getTokens()), std::runtime_error);
}