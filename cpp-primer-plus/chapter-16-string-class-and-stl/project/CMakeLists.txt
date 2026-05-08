cmake_minimum_required(VERSION 3.20)

project(chapter_16_string_class_and_stl LANGUAGES CXX)

add_executable(chapter_16_string_class_and_stl src/main.cpp)
target_compile_features(chapter_16_string_class_and_stl PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_16_string_class_and_stl PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_16_string_class_and_stl PRIVATE -Wall -Wextra -Wpedantic)
endif()
