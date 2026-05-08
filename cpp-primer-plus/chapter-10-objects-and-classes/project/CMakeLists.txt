cmake_minimum_required(VERSION 3.20)

project(chapter_10_objects_and_classes LANGUAGES CXX)

add_executable(chapter_10_objects_and_classes src/main.cpp)
target_compile_features(chapter_10_objects_and_classes PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_10_objects_and_classes PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_10_objects_and_classes PRIVATE -Wall -Wextra -Wpedantic)
endif()
