include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG release-1.12.1
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
  OP10_tests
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
  OP10_tests
  OP10
  GTest::gtest_main
)

target_include_directories(OP10_tests PUBLIC ${PROJECT_SOURCE_DIR})

include(GoogleTest)

gtest_discover_tests(OP10_tests)