cmake_minimum_required(VERSION 3.20)

project(chapter_13_class_inheritance LANGUAGES CXX)

add_executable(chapter_13_class_inheritance src/main.cpp)
target_compile_features(chapter_13_class_inheritance PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_13_class_inheritance PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_13_class_inheritance PRIVATE -Wall -Wextra -Wpedantic)
endif()
