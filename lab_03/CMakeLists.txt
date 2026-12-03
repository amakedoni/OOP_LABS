cmake_minimum_required(VERSION 3.20)
project(lab_03)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab_03 main.cpp book.cpp BookSet.cpp)

find_package(GTest REQUIRED)
add_executable(lab_03_tests tests.cpp book.cpp BookSet.cpp)
target_link_libraries(lab_03_tests GTest::gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(lab_03_tests)
