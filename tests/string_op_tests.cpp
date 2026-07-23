#include <string>
#include <vector>

#include <../include/itmoscript/interpreter.h>
#include <gtest/gtest.h>

TEST(StringOperationsSuite, Concatenation) {
    std::stringstream input(R"(
        print("Hello" + " " + "World")
        print("abc" + "def")
        print("" + "hello")
        print("hello" + "")
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "Hello Worldabcdefhellohello");
}

TEST(StringOperationsSuite, Subtraction) {
    std::stringstream input(R"(
        print("Hello World" - "World")
        print("testing" - "ing")
        print("nomatch" - "xyz")
        print("Hello" - "Hello")
        print("abc" - "")
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "Hello testnomatchabc");
}

TEST(StringOperationsSuite, Multiplication) {
    std::stringstream input(R"(
        print("abc" * 3)
        print("x" * 2.5)
        print("test" * 0)
        print("" * 5)
        print("hello" * 1)
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "abcabcabcxxhello");
}

TEST(StringOperationsSuite, Indexing) {
    std::stringstream input(R"(
        s = "Hello"
        print(s[0])
        print(s[4])
        print(s[-1])
        print(s[-5])
        print(s[2])
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "HooHl");
}

TEST(StringOperationsSuite, Slicing) {
    std::stringstream input(R"(
        s = "Hello World"
        print(s[:5])
        print(s[6:])
        print(s[1:4])
        print(s[:])
        print(s[0:0])
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "HelloWellHello World");
}


TEST(StringOperationsSuite, EmptyStringOperations) {
    std::stringstream input(R"(
        print("" + "")
        print("hello" - "hello")
        print("" * 10)
        print(len(""))
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "0");
}

TEST(StringOperationsSuite, SlicingEdgeCases) {
    std::stringstream input(R"(
        s = "test"
        print(s[10:])
        print(s[:10])
        print(s[-10:])
        print(s[:-10])
        print(s[2:1])
    )");
    std::ostringstream output;
    
    ASSERT_FALSE(interpret(input, output));
}

TEST(StringOperationsSuite, UnicodeHandling) {
    std::stringstream input(R"(
        s = "Hello"
        print(len(s))
        print(s[0])
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "5H");
}