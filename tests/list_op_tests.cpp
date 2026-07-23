#include <string>
#include <vector>

#include <../include/itmoscript/interpreter.h>
#include <gtest/gtest.h>


TEST(ListOperationsSuite, Concatenation) {
    std::stringstream input(R"(
        a = [1, 2]
        b = [3, 4]
        c = a + b
        print(len(c))
        
        empty = []
        d = empty + [1, 2, 3]
        print(len(d))
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "43");
}

TEST(ListOperationsSuite, Multiplication) {
    std::stringstream input(R"(
        a = [1, 2]
        b = a * 3
        print(len(b))
        
        c = [1] * 0
        print(len(c))
        
        d = [] * 5
        print(len(d))
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "600");
}

TEST(ListOperationsSuite, Indexing) {
    std::stringstream input(R"(
        lst = [10, 20, 30, 40, 50]
        print(lst[0])
        print(lst[2])
        print(lst[-1])
        print(lst[-2])
        print(lst[4])
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "1030504050");
}

TEST(ListOperationsSuite, NestedListOperations) {
    std::stringstream input(R"(
        matrix = [[1, 2], [3, 4]]
        print(len(matrix))
        print(len(matrix[0]))
        print(matrix[0][1])
        print(matrix[1][0])
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "2223");
}

TEST(ListOperationsSuite, ModifyingLists) {
    std::stringstream input(R"(
        lst = [1, 2, 3]
        lst[1] = 10
        print(lst[1])
        
        lst[-1] = 99
        print(lst[-1])
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "1099");
}

TEST(ListOperationsSuite, EmptyListOperations) {
    std::stringstream input(R"(
        empty = []
        print(len(empty))
        
        a = empty + [1, 2, 3]
        print(len(a))
        
        b = empty * 10
        print(len(b))
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "030");
}

TEST(ListOperationsSuite, MixedTypeList) {
    std::stringstream input(R"(
        mixed = [1, "hello", [1, 2], nil, function() end function]
        print(len(mixed))
        print(mixed[1])
        print(len(mixed[2]))
    )");
    std::ostringstream output;
    
    ASSERT_TRUE(interpret(input, output));
    EXPECT_EQ(output.str(), "5hello2");
}