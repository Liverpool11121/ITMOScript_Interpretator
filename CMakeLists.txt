cmake_minimum_required(VERSION 3.16)

project(ITMOScript_Interpretator
        VERSION 1.0.1
        DESCRIPTION "Interpreter for the ITMOScript language"
        LANGUAGES CXX
)

option(ITMOSCRIPT_BUILD_CLI "Build the ITMOScript command-line application" ON)
option(BUILD_TESTING "Build the ITMOScript test suite" OFF)
option(ITMOSCRIPT_FETCH_GTEST "Download GoogleTest when it is not installed" ON)

# delete later
option(ITMOSCRIPT_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

add_subdirectory(src)

include_directories(include)

if(ITMOSCRIPT_BUILD_CLI)
    add_subdirectory(app)
endif()

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()