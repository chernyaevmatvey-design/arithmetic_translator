#include "expression_evaluator.h"
#include "tokenizer.h"
#include "syntax_checker.h"
#include "infix_to_postfix.h"
#include "calculator.h"

double ExpressionEvaluator::evaluate(const std::string& expression) {
    Tokenizer tokenizer(expression);
    const auto& tokens = tokenizer.getTokens();

    SyntaxChecker checker(tokens);
    checker.check();

    InfixToPostfix converter(tokens);
    const auto& postfix = converter.getPostfix();

    Calculator calculator(postfix);
    return calculator.getResult();
}