cmake_minimum_required(VERSION 3.16)
project(OP10 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_library(OP10 STATIC
    src/LibParser.cpp
    src/LexicalAnalyzer.cpp
    src/AST.cpp
    src/Value.cpp
    src/Parser.cpp
    src/interpreter.cpp
    src/interpretator.cpp
)

add_executable(OP10_main bin/main.cpp)
target_link_libraries(OP10_main OP10)

add_subdirectory(tests)