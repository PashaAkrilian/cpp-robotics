cmake_minimum_required(VERSION 3.14)
project(cross_demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

option(BUILD_TESTS "Build unit tests" ON)

add_library(cross_core src/stats.cpp)
target_include_directories(cross_core PUBLIC include)

add_executable(cross_demo app/main.cpp)
target_link_libraries(cross_demo PRIVATE cross_core)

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
    add_executable(cross_tests tests/stats_test.cpp)
    target_link_libraries(cross_tests PRIVATE cross_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(cross_tests)
endif()