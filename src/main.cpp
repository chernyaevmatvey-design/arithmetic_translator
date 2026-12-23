#include "expression_evaluator.h"
#include <iostream>
#include <string>

int main() {
    setlocale(LC_ALL, "Russian");

    std::string expressions[] = {
        "4.5 - 1.2",
        "2 + 3 * 4",
        "(2 + 3) * 4",
        "2 ^ 3 ^ 2",
        "-5 + 10",
        "(-3) * (4 + 2)",
        "346гпрмывывро",
        "56+*67",
        "10 / 0",
        "((2 + 3)"
    };

    for (const auto& expr : expressions) {
        std::cout << "Выражение: " << expr << std::endl;
        try {
            double result = ExpressionEvaluator::evaluate(expr);
            std::cout << "Результат: " << result << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
        std::cout << "-------------------" << std::endl;
    }

    return 0;
}