cmake_minimum_required(VERSION 3.20)

project(chapter_18_new_cpp_standard LANGUAGES CXX)

add_executable(chapter_18_new_cpp_standard src/main.cpp)
target_compile_features(chapter_18_new_cpp_standard PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_18_new_cpp_standard PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_18_new_cpp_standard PRIVATE -Wall -Wextra -Wpedantic)
endif()
