#include <gtest/gtest.h>
#include "expression_evaluator.h"

TEST(ExpressionEvaluatorTest, SimpleAddition) {
    EXPECT_DOUBLE_EQ(ExpressionEvaluator::evaluate("2 + 3"), 5.0);
}

TEST(ExpressionEvaluatorTest, OperatorPrecedence) {
    EXPECT_DOUBLE_EQ(ExpressionEvaluator::evaluate("2 + 3 * 4"), 14.0);
}

TEST(ExpressionEvaluatorTest, Parentheses) {
    EXPECT_DOUBLE_EQ(ExpressionEvaluator::evaluate("(2 + 3) * 4"), 20.0);
}

TEST(ExpressionEvaluatorTest, PowerRightAssociative) {
    EXPECT_DOUBLE_EQ(ExpressionEvaluator::evaluate("2 ^ 3 ^ 2"), 512.0);
}

TEST(ExpressionEvaluatorTest, UnaryMinus) {
    EXPECT_DOUBLE_EQ(ExpressionEvaluator::evaluate("-5 + 10"), 5.0);
}

TEST(ExpressionEvaluatorTest, ComplexExpression) {
    EXPECT_DOUBLE_EQ(ExpressionEvaluator::evaluate("(-3) * (4 + 2)"), -18.0);
}

TEST(ExpressionEvaluatorTest, DecimalNumbers) {
    EXPECT_NEAR(ExpressionEvaluator::evaluate("4.5 - 1.2"), 3.3, 1e-9);
}

TEST(ExpressionEvaluatorTest, InvalidCharacter) {
    EXPECT_THROW(ExpressionEvaluator::evaluate("5 + a"), std::runtime_error);
}

TEST(ExpressionEvaluatorTest, MissingOperand) {
    EXPECT_THROW(ExpressionEvaluator::evaluate("5 + * 3"), std::runtime_error);
}

TEST(ExpressionEvaluatorTest, DivisionByZero) {
    EXPECT_THROW(ExpressionEvaluator::evaluate("10 / 0"), std::runtime_error);
}

TEST(ExpressionEvaluatorTest, UnbalancedParentheses) {
    EXPECT_THROW(ExpressionEvaluator::evaluate("((2 + 3)"), std::runtime_error);
}

TEST(ExpressionEvaluatorTest, EmptyExpression) {
    EXPECT_THROW(ExpressionEvaluator::evaluate(""), std::runtime_error);
}