cmake_minimum_required(VERSION 3.5)
project(Huffman VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.cpp
    src/Huffman.cpp
)

add_executable(huffman ${SOURCES})
target_include_directories(huffman PRIVATE include)

if(MSVC)
    target_compile_options(huffman PRIVATE /W4)
else()
    target_compile_options(huffman PRIVATE -Wall -Wextra -Wpedantic)
endif()
