cmake_minimum_required(VERSION 3.20)

project(chapter_05_loops_and_relational_expressions LANGUAGES CXX)

add_executable(chapter_05_loops_and_relational_expressions src/main.cpp)
target_compile_features(chapter_05_loops_and_relational_expressions PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_05_loops_and_relational_expressions PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_05_loops_and_relational_expressions PRIVATE -Wall -Wextra -Wpedantic)
endif()
