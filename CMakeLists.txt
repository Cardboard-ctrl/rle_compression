cmake_minimum_required(VERSION 3.16)

project(rle_cpp_workshop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(rle_tool
    src/main.cpp
    src/rle.cpp
)

target_include_directories(rle_tool PRIVATE src)
