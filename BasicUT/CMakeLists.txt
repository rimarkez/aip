cmake_minimum_required(VERSION 3.16)
project(BasicUT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_library(Converter src/Converter.cpp)
target_include_directories(Converter PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

add_executable(BasicUT src/main.cpp)
target_link_libraries(BasicUT PRIVATE Converter)

add_executable(BasicUTRunner tests/testMain.cpp)
target_link_libraries(BasicUTRunner PRIVATE Converter)

if(BUILD_TESTING)
    add_test(NAME BasicUTRunner COMMAND BasicUTRunner)
endif()
