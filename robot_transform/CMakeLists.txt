cmake_minimum_required(VERSION 3.14)
project(robot_transform LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

find_package(Eigen3 3.3 REQUIRED NO_MODULE)

add_library(xf_core
    src/transform.cpp
    src/frame_graph.cpp
)
target_include_directories(xf_core PUBLIC include)
target_link_libraries(xf_core PUBLIC Eigen3::Eigen)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(xf_tests
    tests/transform_test.cpp
    tests/frame_graph_test.cpp
)
target_link_libraries(xf_tests PRIVATE xf_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(xf_tests)