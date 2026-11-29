cmake_minimum_required(VERSION 3.14)
project(pid_loop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

add_library(ctl_core src/pid.cpp)
target_include_directories(ctl_core PUBLIC include)

add_executable(pid_demo app/main.cpp)
target_link_libraries(pid_demo PRIVATE ctl_core)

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
    add_executable(ctl_tests
        tests/pid_test.cpp
        tests/timer_test.cpp
    )
    target_link_libraries(ctl_tests PRIVATE ctl_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(ctl_tests)
endif()