cmake_minimum_required(VERSION 3.20)

project(chapter_01_preliminaries LANGUAGES CXX)

add_executable(chapter_01_preliminaries src/main.cpp)
target_compile_features(chapter_01_preliminaries PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_01_preliminaries PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_01_preliminaries PRIVATE -Wall -Wextra -Wpedantic)
endif()
