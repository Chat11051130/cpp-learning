cmake_minimum_required(VERSION 3.20)

project(chapter_03_dealing_with_data LANGUAGES CXX)

add_executable(chapter_03_dealing_with_data src/main.cpp)
target_compile_features(chapter_03_dealing_with_data PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_03_dealing_with_data PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_03_dealing_with_data PRIVATE -Wall -Wextra -Wpedantic)
endif()
