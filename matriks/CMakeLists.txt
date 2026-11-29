cmake_minimum_required(VERSION 3.14)
project(matrix_lib LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(matrix_demo main.cpp)
target_include_directories(matrix_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

enable_testing()
add_executable(matrix_tests tests/matrix_test.cpp)
target_include_directories(matrix_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(matrix_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(matrix_tests)