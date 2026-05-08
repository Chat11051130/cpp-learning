cmake_minimum_required(VERSION 3.20)

project(chapter_02_getting_started LANGUAGES CXX)

add_executable(chapter_02_getting_started src/main.cpp)
target_compile_features(chapter_02_getting_started PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_02_getting_started PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_02_getting_started PRIVATE -Wall -Wextra -Wpedantic)
endif()
