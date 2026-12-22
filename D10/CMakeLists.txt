add_executable(test_d10_resolution tests/test.cpp)
target_link_libraries(test_d10_resolution PRIVATE GTest::gtest_main)

add_executable(run_d10 main.cpp)
add_executable(run_d10_latex latex.cpp)