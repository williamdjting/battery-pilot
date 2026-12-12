cmake_minimum_required(VERSION 3.20)
project(hello LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # clangd reads this

add_executable(hello src/main.cpp)
target_compile_options(hello PRIVATE -Wall -Wextra -Wpedantic)