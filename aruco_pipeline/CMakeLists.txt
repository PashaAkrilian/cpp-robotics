cmake_minimum_required(VERSION 3.14)
project(aruco_pipeline LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options(-Wall -Wextra -Wpedantic)

find_package(OpenCV 4.7 REQUIRED)

add_library(vision_core src/aruco_detector.cpp)
target_include_directories(vision_core PUBLIC include)
target_link_libraries(vision_core PUBLIC ${OpenCV_LIBS})

add_executable(gen_marker app/gen_marker.cpp)
target_link_libraries(gen_marker PRIVATE vision_core)

add_executable(detect_demo app/main.cpp)
target_link_libraries(detect_demo PRIVATE vision_core)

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
	add_executable(vision_tests tests/detector_test.cpp)
	target_link_libraries(vision_tests PRIVATE vision_core GTest::gtest_main)

	include(GoogleTest)
	gtest_discover_tests(vision_tests)
endif()

