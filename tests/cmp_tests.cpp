#include <gtest/gtest.h>
#include <sstream>
#include "../include/itmoscript/interpreter.h"

TEST(ComparisonSuite, NumberComparisons) {
    std::stringstream input(R"(
        print(5 == 5)
        print(3 != 7)
        print(10 > 5)
        print(2 < 8)
        print(4 >= 4)
        print(9 <= 10)
        print(5 >= 6)
        print(10 <= 9)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "truetruetruetruetruetruefalsefalse");
}

TEST(ComparisonSuite, FloatingPointComparisons) {
    std::stringstream input(R"(
        print(3.14 == 3.14)
        print(3.14 != 3.15)
        print(2.5 > 2.4)
        print(1.1 < 1.2)
        print(5.0 == 5)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "truetruetruetruetrue");
}

TEST(ComparisonSuite, StringComparisons) {
    std::stringstream input(R"(
        print("abc" == "abc")
        print("abc" != "def")
        print("abc" < "def")
        print("xyz" > "abc")
        print("apple" <= "banana")
        print("zebra" >= "apple")
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "truetruetruetruetruetrue");
}

TEST(ComparisonSuite, StringLexicographicOrder) {
    std::stringstream input(R"(
        print("a" < "b")
        print("aa" < "ab")
        print("A" < "a") 
        print("10" > "2")
        print("" < "a")
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "truetruetruefalsetrue");
}

TEST(ComparisonSuite, NilComparisons) {
    std::stringstream input(R"(
        print(nil != nil)
        print(nil != 5)
        print(nil != "string")
        print(nil != [1, 2, 3])
        print(nil == false)
        print(nil != true)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "falsetruetruetruefalsetrue");
}

TEST(ComparisonSuite, BooleanComparisons) {
    std::stringstream input(R"(
        print(true == true)
        print(false == false)
        print(true != false)
        print(true == 1)
        print(false == 0)
        print(true > false)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "truetruetruetruetruetrue");
}

TEST(ComparisonSuite, ListComparisons) {
    std::stringstream input(R"(
        print([1, 2, 3] == [1, 2, 3])
        print([1, 2] != [1, 2, 3])
        print([] == [])
        print([1] != [2])
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "truetruetruetrue");
}

TEST(ComparisonSuite, ChainedComparisons) {
    std::stringstream input(R"(
        a = 5
        b = 10
        c = 15
        print(a < b and b < c)
        print(a == 5 and b == 10)
        print(a != b and b != c)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "truetruetrue");
}

TEST(ComparisonSuite, EdgeCaseNumbers) {
    std::stringstream input(R"(
        print(0 == -0)
        print(1e10 == 10000000000)
        print(0.1 + 0.2 == 0.3) // my favorite example)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "truetruefalse");
}

TEST(ComparisonSuite, CaseSensitiveStrings) {
    std::stringstream input(R"(
        print("Hello" == "hello")
        print("ABC" != "abc")
        print("A" < "a")
        print("Z" < "a")
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "falsetruetruetrue");
}