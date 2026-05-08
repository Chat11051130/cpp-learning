cmake_minimum_required(VERSION 3.20)

project(chapter_06_branching_statements_and_logical_operators LANGUAGES CXX)

add_executable(chapter_06_branching_statements_and_logical_operators src/main.cpp)
target_compile_features(chapter_06_branching_statements_and_logical_operators PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_06_branching_statements_and_logical_operators PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_06_branching_statements_and_logical_operators PRIVATE -Wall -Wextra -Wpedantic)
endif()
