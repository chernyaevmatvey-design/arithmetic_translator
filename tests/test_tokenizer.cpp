#include <gtest/gtest.h>
#include "tokenizer.h"

TEST(TokenizerTest, SimpleNumber) {
    Tokenizer t("42");
    auto tokens = t.getTokens();
    ASSERT_EQ(tokens.size(), 1);
    EXPECT_EQ(tokens[0].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(tokens[0].value, 42.0);
}

TEST(TokenizerTest, DecimalNumber) {
    Tokenizer t("3.14");
    auto tokens = t.getTokens();
    ASSERT_EQ(tokens.size(), 1);
    EXPECT_EQ(tokens[0].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(tokens[0].value, 3.14);
}

TEST(TokenizerTest, SimpleExpression) {
    Tokenizer t("4.5 - 1.2");
    auto tokens = t.getTokens();
    ASSERT_EQ(tokens.size(), 3);
    EXPECT_EQ(tokens[0].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(tokens[0].value, 4.5);
    EXPECT_EQ(tokens[1].type, TokenType::Minus);
    EXPECT_EQ(tokens[2].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(tokens[2].value, 1.2);
}

TEST(TokenizerTest, UnaryMinusAtStart) {
    Tokenizer t("-5");
    auto tokens = t.getTokens();
    ASSERT_EQ(tokens.size(), 2);
    EXPECT_EQ(tokens[0].type, TokenType::UnarMinus);
    EXPECT_EQ(tokens[1].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(tokens[1].value, 5.0);
}

TEST(TokenizerTest, UnaryMinusAfterParen) {
    Tokenizer t("(-3)");
    auto tokens = t.getTokens();
    ASSERT_EQ(tokens.size(), 4);
    EXPECT_EQ(tokens[0].type, TokenType::LParen);
    EXPECT_EQ(tokens[1].type, TokenType::UnarMinus);
    EXPECT_EQ(tokens[2].type, TokenType::Number);
    EXPECT_EQ(tokens[3].type, TokenType::RParen);
}

TEST(TokenizerTest, InvalidCharacter) {
    EXPECT_THROW(Tokenizer t("5 + a"), std::runtime_error);
}

TEST(TokenizerTest, MultipleDots) {
    EXPECT_THROW(Tokenizer t("1.2.3"), std::runtime_error);
}