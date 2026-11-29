cmake_minimum_required(VERSION 3.14)
project(mavlink_link LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options(-Wall -Wextra -Wpedantic)

include(FetchContent)
cmake_policy(SET CMP0169 OLD)
FetchContent_Declare(
    mavlink_c
    GIT_REPOSITORY https://github.com/mavlink/c_library_v2.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)
FetchContent_GetProperties(mavlink_c)
if(NOT mavlink_c_POPULATED)
    FetchContent_Populate(mavlink_c)
endif()

add_library(mavlink_headers INTERFACE)
target_include_directories(mavlink_headers SYSTEM INTERFACE ${mavlink_c_SOURCE_DIR})

add_library(link_core
    src/mav_codec.cpp
    src/udp_link.cpp
    src/tcp_link.cpp
)
target_include_directories(link_core PUBLIC include)
target_link_libraries(link_core PUBLIC mavlink_headers)

add_executable(link_demo app/main.cpp)
target_link_libraries(link_demo PRIVATE link_core)

option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(link_tests
        tests/mav_codec_test.cpp
        tests/udp_link_test.cpp
    )
    target_link_libraries(link_tests PRIVATE link_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(link_tests)
endif()
