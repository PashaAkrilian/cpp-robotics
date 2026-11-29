cmake_minimum_required(VERSION 3.14)
project(vector_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

option(ENABLE_SANITIZERS "Build with ASan and UBSan" ON)
if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(vector_demo main.cpp)
target_include_directories(vector_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(vector_tests tests/vector_test.cpp)
target_include_directories(vector_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(vector_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(vector_tests)