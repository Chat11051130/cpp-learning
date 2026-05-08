cmake_minimum_required(VERSION 3.20)

project(chapter_04_compound_types LANGUAGES CXX)

add_executable(chapter_04_compound_types src/main.cpp)
target_compile_features(chapter_04_compound_types PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_04_compound_types PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_04_compound_types PRIVATE -Wall -Wextra -Wpedantic)
endif()
