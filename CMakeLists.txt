cmake_minimum_required(VERSION 3.14)

project(ArithmeticTranslator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(run_tests
    tests/test_tokenizer.cpp
    tests/test_syntax_checker.cpp
    tests/test_infix_to_postfix.cpp
    tests/test_calculator.cpp
    tests/test_expression_evaluator.cpp
    src/tokenizer.cpp
    src/syntax_checker.cpp
    src/infix_to_postfix.cpp
    src/calculator.cpp
    src/expression_evaluator.cpp
)

target_include_directories(run_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(run_tests PRIVATE
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(run_tests)

add_executable(main_app
    src/main.cpp
    src/tokenizer.cpp
    src/syntax_checker.cpp
    src/infix_to_postfix.cpp
    src/calculator.cpp
    src/expression_evaluator.cpp
)

target_include_directories(main_app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)