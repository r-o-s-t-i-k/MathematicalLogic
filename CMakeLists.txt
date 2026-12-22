cmake_minimum_required(VERSION 4.0)

project(codes LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/tools/cmake")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

include(tools/cmake/BuildFlags.cmake)

find_package(GTest REQUIRED)

add_compile_options(
        -Werror
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
)

enable_testing()
add_subdirectory(D10)
