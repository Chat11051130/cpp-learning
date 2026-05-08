cmake_minimum_required(VERSION 3.20)

project(chapter_11_working_with_classes LANGUAGES CXX)

add_executable(chapter_11_working_with_classes src/main.cpp)
target_compile_features(chapter_11_working_with_classes PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_11_working_with_classes PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_11_working_with_classes PRIVATE -Wall -Wextra -Wpedantic)
endif()
