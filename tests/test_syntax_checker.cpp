#include <gtest/gtest.h>
#include "syntax_checker.h"
#include "tokenizer.h"

TEST(SyntaxCheckerTest, ValidSimpleExpression) {
    Tokenizer t("2 + 3");
    auto tokens = t.getTokens();
    SyntaxChecker checker(tokens);
    EXPECT_NO_THROW(checker.check());
}

TEST(SyntaxCheckerTest, ValidExpressionWithParentheses) {
    Tokenizer t("(2 + 3) * 4");
    auto tokens = t.getTokens();
    SyntaxChecker checker(tokens);
    EXPECT_NO_THROW(checker.check());
}

TEST(SyntaxCheckerTest, ValidUnaryMinus) {
    Tokenizer t("-5 + 10");
    auto tokens = t.getTokens();
    SyntaxChecker checker(tokens);
    EXPECT_NO_THROW(checker.check());
}

TEST(SyntaxCheckerTest, ValidPowerExpression) {
    Tokenizer t("2 ^ 3 ^ 2");
    auto tokens = t.getTokens();
    SyntaxChecker checker(tokens);
    EXPECT_NO_THROW(checker.check());
}

TEST(SyntaxCheckerTest, EmptyExpression) {
    std::vector<Token> tokens;
    SyntaxChecker checker(tokens);
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, MissingOperator) {
    Tokenizer t("5 3");
    auto tokens = t.getTokens();
    SyntaxChecker checker(tokens);
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, MissingOperand) {
    Tokenizer t("5 + * 3");
    auto tokens = t.getTokens();
    SyntaxChecker checker(tokens);
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, UnbalancedParentheses) {
    Tokenizer t("((2 + 3)");
    auto tokens = t.getTokens();
    SyntaxChecker checker(tokens);
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, InvalidStart) {
    Tokenizer t("+ 5");
    auto tokens = t.getTokens();
    SyntaxChecker checker(tokens);
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, InvalidEnd) {
    Tokenizer t("5 +");
    auto tokens = t.getTokens();
    SyntaxChecker checker(tokens);
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, MinusBecomesUnarMinusAfterSyntaxCheck) {
    Tokenizer t("-5 + 10");
    auto tokens = t.getTokens();
    EXPECT_EQ(tokens[0].type, TokenType::Minus);

    SyntaxChecker checker(tokens);
    checker.check();
    EXPECT_EQ(tokens[0].type, TokenType::UnarMinus);
}