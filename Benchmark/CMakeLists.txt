cmake_minimum_required(VERSION 3.16)
project(Benchmark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_library(BenchmarkCore src/Timer.cpp)
target_include_directories(BenchmarkCore PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

add_executable(Benchmark src/main.cpp)
target_link_libraries(Benchmark PRIVATE BenchmarkCore)

add_executable(BenchmarkUTRunner tests/testMain.cpp)
target_link_libraries(BenchmarkUTRunner PRIVATE BenchmarkCore)

if(BUILD_TESTING)
    add_test(NAME BenchmarkUTRunner COMMAND BenchmarkUTRunner)
endif()
