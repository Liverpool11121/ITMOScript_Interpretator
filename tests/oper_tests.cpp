#include <string>
#include <vector>

#include <../include/itmoscript/interpreter.h>
#include <gtest/gtest.h>

TEST(ArithmeticSuite, BasicOperations) {
    std::stringstream input(R"(
        print(5 + 3)
        print(10 - 4)
        print(6 * 7)
        print(15 / 3)
        print(17 % 5)
        print(2 ^ 3)
        print(-5)
        print(+7)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "8642528-57");
}

TEST(ArithmeticSuite, FloatingPoint) {
    std::stringstream input(R"(
        print(3.14 + 2.86)
        print(10.5 / 2.0)
        print(2.5 ^ 2)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "65.256.25");
}

TEST(ArithmeticSuite, OperatorPrecedence) {
    std::stringstream input(R"(
        print(2 + 3 * 4)
        print((2 + 3) * 4)
        print(2 ^ 3 * 4)
        print(2 * 3 ^ 4)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "142032162");
}

TEST(ArithmeticSuite, UnaryOperators) {
    std::stringstream input(R"(
        x = 5
        print(-x)
        print(+x)
        print(--x)  // double negative
        print(+-x)  // positive negative
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "-555-5");
}

TEST(ArithmeticSuite, ModuloWithNegatives) {
    std::stringstream input(R"(
        print(7 % 3)
        print(-7 % 3)
        print(7 % -3)
        print(-7 % -3)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "1-11-1");
}

TEST(ArithmeticSuite, PowerOperations) {
    std::stringstream input(R"(
        print(2 ^ 3)
        print(3 ^ 2)
        print(2 ^ 0)
        print(0 ^ 2)
        print(2 ^ -1)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "89100.5");
}

TEST(ArithmeticSuite, LargeNumbers) {
    std::stringstream input(R"(
        print(1000000 + 1000000)
        print(999999 * 999999)
        print(1e6 / 1e3)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "20000009999980000011000");
}

TEST(ArithmeticSuite, ZeroOperations) {
    std::stringstream input(R"(
        print(0 + 5)
        print(5 + 0)
        print(0 * 5)
        print(5 * 0)
        print(0 - 5)
        print(5 - 0)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "5500-55");
}