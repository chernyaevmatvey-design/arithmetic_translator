#include <gtest/gtest.h>
#include "calculator.h"
#include "infix_to_postfix.h"
#include "syntax_checker.h"
#include "tokenizer.h"

namespace {
    double eval(const std::string& expr) {
        Tokenizer t(expr);
        auto tokens = t.getTokens();
        SyntaxChecker checker(tokens);
        checker.check();
        InfixToPostfix conv(tokens);
        Calculator calc(conv.getPostfix());
        return calc.getResult();
    }
}

TEST(CalculatorTest, SimpleAddition) {
    EXPECT_DOUBLE_EQ(eval("2 + 3"), 5.0);
}

TEST(CalculatorTest, SimpleSubtraction) {
    EXPECT_DOUBLE_EQ(eval("10 - 4"), 6.0);
}

TEST(CalculatorTest, OperatorPrecedence) {
    EXPECT_DOUBLE_EQ(eval("2 + 3 * 4"), 14.0);
}

TEST(CalculatorTest, ParenthesesChangePrecedence) {
    EXPECT_DOUBLE_EQ(eval("(2 + 3) * 4"), 20.0);
}

TEST(CalculatorTest, RightAssociativePower) {
    EXPECT_DOUBLE_EQ(eval("2 ^ 3 ^ 2"), 512.0);
}

TEST(CalculatorTest, UnaryMinus) {
    EXPECT_DOUBLE_EQ(eval("-5"), -5.0);
}

TEST(CalculatorTest, UnaryMinusInExpression) {
    EXPECT_DOUBLE_EQ(eval("-5 + 10"), 5.0);
}

TEST(CalculatorTest, ComplexExpression) {
    EXPECT_DOUBLE_EQ(eval("(-3) * (4 + 2)"), -18.0);
}

TEST(CalculatorTest, Division) {
    EXPECT_NEAR(eval("10 / 4"), 2.5, 1e-9);
}

TEST(CalculatorTest, DecimalNumbers) {
    EXPECT_NEAR(eval("4.5 - 1.2"), 3.3, 1e-9);
}

TEST(CalculatorTest, DivisionByZero) {
    EXPECT_THROW(eval("10 / 0"), std::runtime_error);
}