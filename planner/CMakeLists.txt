cmake_minimum_required(VERSION 3.14)
project(planner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

add_library(plan_core
    src/astar.cpp
    src/rrt.cpp
)
target_include_directories(plan_core PUBLIC include)

add_executable(planner_demo app/main.cpp)
target_link_libraries(planner_demo PRIVATE plan_core)

option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(plan_tests
        tests/astar_test.cpp
        tests/rrt_test.cpp
    )
    target_link_libraries(plan_tests PRIVATE plan_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(plan_tests)
endif()