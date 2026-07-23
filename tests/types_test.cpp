#include <gtest/gtest.h>
#include <sstream>
#include "../include/itmoscript/interpreter.h"


TEST(TypesTestSuite, IntTest) {
    std::string code = R"(
        x = 1
        y = 2
        z = 3 * x + y
        print(z)
    )";

    std::string expected = "5";

    std::istringstream input(code);
    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    std::cout << output.str() << std::endl;
    ASSERT_EQ(output.str(), expected);
}

TEST(BasicTypesSuite, Numbers) {
    std::stringstream input("print(42)\nprint(-3.14)\nprint(1.23e-4)\nprint(true)\nprint(false)");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "42-3.140.000123truefalse");
}

TEST(BasicTypesSuite, Strings) {
    std::stringstream input("print(\"Hello World\")\nprint(\"Some \\\"string\\\" type\")");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "Hello WorldSome \"string\" type");
}

TEST(BasicTypesSuite, Lists) {
    std::stringstream input("print([1, 2, 3])\nprint([\"a\", \"b\", \"c\"])");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
}

TEST(BasicTypesSuite, NilType) {
    std::stringstream input("print(nil)");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
}

TEST(BasicTypesSuite, ScientificNotation) {
    std::stringstream input(R"(
        print(1e3)
        print(2.5e-2)
        print(1.23E+4)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "10000.02512300");
}

TEST(BasicTypesSuite, BooleanLiterals) {
    std::stringstream input(R"(
        a = true
        b = false
        print(a)
        print(b)
        print(true == 1)
        print(false == 0)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "truefalsetruetrue");
}

TEST(BasicTypesSuite, EmptyList) {
    std::stringstream input("print(len([]))");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "0");
}

TEST(BasicTypesSuite, EmptyString) {
    std::stringstream input("print(len(\"\"))");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "0");
}

TEST(BasicTypesSuite, MixedTypeList) {
    std::stringstream input(R"(
        mixed = [1, "hello", true, nil, [1, 2]]
        print(len(mixed))
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "5");
}

TEST(BasicTypesSuite, NestedLists) {
    std::stringstream input(R"(
        nested = [[1, 2], [3, 4], [5, 6]]
        print(len(nested))
        print(len(nested[0]))
        print(nested[1][1])
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "324");
}
