#include <gtest/gtest.h>
#include "syntax_checker.h"
#include "tokenizer.h"

TEST(SyntaxCheckerTest, ValidSimpleExpression) {
    Tokenizer t("2 + 3");
    SyntaxChecker checker(t.getTokens());
    EXPECT_NO_THROW(checker.check());
}

TEST(SyntaxCheckerTest, ValidExpressionWithParentheses) {
    Tokenizer t("(2 + 3) * 4");
    SyntaxChecker checker(t.getTokens());
    EXPECT_NO_THROW(checker.check());
}

TEST(SyntaxCheckerTest, ValidUnaryMinus) {
    Tokenizer t("-5 + 10");
    SyntaxChecker checker(t.getTokens());
    EXPECT_NO_THROW(checker.check());
}

TEST(SyntaxCheckerTest, ValidPowerExpression) {
    Tokenizer t("2 ^ 3 ^ 2");
    SyntaxChecker checker(t.getTokens());
    EXPECT_NO_THROW(checker.check());
}

TEST(SyntaxCheckerTest, EmptyExpression) {
    std::vector<Token> tokens;
    SyntaxChecker checker(tokens);
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, MissingOperator) {
    Tokenizer t("5 3");
    SyntaxChecker checker(t.getTokens());
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, MissingOperand) {
    Tokenizer t("5 + * 3");
    SyntaxChecker checker(t.getTokens());
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, UnbalancedParentheses) {
    Tokenizer t("((2 + 3)");
    SyntaxChecker checker(t.getTokens());
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, InvalidStart) {
    Tokenizer t("+ 5");
    SyntaxChecker checker(t.getTokens());
    EXPECT_THROW(checker.check(), std::runtime_error);
}

TEST(SyntaxCheckerTest, InvalidEnd) {
    Tokenizer t("5 +");
    SyntaxChecker checker(t.getTokens());
    EXPECT_THROW(checker.check(), std::runtime_error);
}