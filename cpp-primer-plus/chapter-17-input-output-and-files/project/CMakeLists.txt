cmake_minimum_required(VERSION 3.20)

project(chapter_17_input_output_and_files LANGUAGES CXX)

add_executable(chapter_17_input_output_and_files src/main.cpp)
target_compile_features(chapter_17_input_output_and_files PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_17_input_output_and_files PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_17_input_output_and_files PRIVATE -Wall -Wextra -Wpedantic)
endif()
