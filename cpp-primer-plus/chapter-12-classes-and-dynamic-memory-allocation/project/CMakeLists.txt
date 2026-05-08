cmake_minimum_required(VERSION 3.20)

project(chapter_12_classes_and_dynamic_memory_allocation LANGUAGES CXX)

add_executable(chapter_12_classes_and_dynamic_memory_allocation src/main.cpp)
target_compile_features(chapter_12_classes_and_dynamic_memory_allocation PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_12_classes_and_dynamic_memory_allocation PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_12_classes_and_dynamic_memory_allocation PRIVATE -Wall -Wextra -Wpedantic)
endif()
