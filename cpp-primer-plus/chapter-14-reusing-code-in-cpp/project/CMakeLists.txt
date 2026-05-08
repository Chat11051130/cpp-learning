cmake_minimum_required(VERSION 3.20)

project(chapter_14_reusing_code_in_cpp LANGUAGES CXX)

add_executable(chapter_14_reusing_code_in_cpp src/main.cpp)
target_compile_features(chapter_14_reusing_code_in_cpp PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_14_reusing_code_in_cpp PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_14_reusing_code_in_cpp PRIVATE -Wall -Wextra -Wpedantic)
endif()
