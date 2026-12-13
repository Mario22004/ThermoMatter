include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(grid_test grid_test.cpp)
target_link_libraries(grid_test PRIVATE ThermoMatter::core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(grid_test)


add_executable(solver_test solver_test.cpp)
target_link_libraries(solver_test PRIVATE ThermoMatter::core GTest::gtest_main)
gtest_discover_tests(solver_test)
