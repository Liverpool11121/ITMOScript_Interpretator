#include <string>
#include <vector>

#include <../include/itmoscript/interpreter.h>
#include <gtest/gtest.h>

const std::string kUnreachable = "239";

TEST(GameOfLifeBasicTests, GridCreation) {
    std::stringstream input;
    input << R"(
    create_grid = function(width, height)
        grid = []
        for i in range(0, height, 1)
            row = []
            for j in range(0, width, 1)
                push(row, 0)
            end for
            push(grid, row)
        end for
        return grid
    end function

    grid = create_grid(3, 3)
    print(len(grid))
    print(len(grid[0]))
)";

    std::ostringstream output;
    ASSERT_TRUE(interpret(input, output));
    ASSERT_EQ(output.str(), "33");
}