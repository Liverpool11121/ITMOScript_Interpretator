find_package(GTest CONFIG QUIET)

if(NOT GTest_FOUND)
    if(NOT ITMOSCRIPT_FETCH_GTEST)
        message(FATAL_ERROR
                "GoogleTest was not found. Install it, or configure with "
                "-DITMOSCRIPT_FETCH_GTEST=ON."
        )
    endif()

    include(FetchContent)
    FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.15.2
            GIT_SHALLOW TRUE
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(
        itmoscript_tests
        function_test.cpp
        types_test.cpp
        illegal_ops_test.cpp
        loop_and_branch_test.cpp
        oper_tests.cpp
        string_op_tests.cpp
        list_op_tests.cpp
        cmp_tests.cpp
        life_game.cpp
)

target_link_libraries(
        itmoscript_tests
        PRIVATE
        ITMOScript::ITMOScript
        GTest::gtest_main
)

target_compile_features(itmoscript_tests PRIVATE cxx_std_17)

include(GoogleTest)
gtest_discover_tests(itmoscript_tests)
