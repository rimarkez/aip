cmake_minimum_required(VERSION 3.16)
project(EnvironmentTest VERSION 1.2.3 LANGUAGES CXX)

message(STATUS "Project version: ${PROJECT_VERSION}")
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "CMake generator: ${CMAKE_GENERATOR}")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_VERBOSE "Verbose output" OFF)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Version.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/Version.h"
    @ONLY
)

add_executable(EnvironmentTest src/main.cpp)
target_include_directories(EnvironmentTest PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")

if(ENABLE_VERBOSE)
    target_compile_definitions(EnvironmentTest PRIVATE ENABLE_VERBOSE)
endif()

if(MSVC)
    target_compile_options(EnvironmentTest PRIVATE /Zc:__cplusplus)
endif()
