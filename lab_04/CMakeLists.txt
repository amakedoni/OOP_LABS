
cmake_minimum_required(VERSION 3.20)

project(lab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable sanitizers" OFF)

if(ENABLE_SANITIZERS)
    add_compile_options(
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -g
    )

    add_link_options(-fsanitize=address,undefined)
endif()

add_executable(lab4 main.cpp electronics.cpp)

target_compile_options(lab4 PRIVATE -Wall -Wextra -Wpedantic)

include(FetchContent)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(BUILD_GMOCK OFF CACHE BOOL "Build Google Mock" FORCE)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(lab4_tests tests.cpp electronics.cpp)

target_compile_options(lab4_tests PRIVATE -Wall -Wextra -Wpedantic)

target_link_libraries(lab4_tests PRIVATE GTest::gtest_main)

include(GoogleTest)

gtest_discover_tests(lab4_tests)
