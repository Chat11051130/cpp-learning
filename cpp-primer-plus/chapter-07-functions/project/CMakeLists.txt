cmake_minimum_required(VERSION 3.20)

project(chapter_07_functions LANGUAGES CXX)

add_executable(chapter_07_functions src/main.cpp)
target_compile_features(chapter_07_functions PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_07_functions PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_07_functions PRIVATE -Wall -Wextra -Wpedantic)
endif()
