cmake_minimum_required(VERSION 3.16)
project(lab4_allocators LANGUAGES CXX)

# Лабораторная работа рассчитана на стандарт C++11.
# 本实验基于 C++11 标准。
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab4 src/main.cpp)
target_include_directories(lab4 PRIVATE include)

if(MSVC)
    target_compile_options(lab4 PRIVATE /W4)
else()
    target_compile_options(lab4 PRIVATE -Wall -Wextra -Wpedantic)
endif()
