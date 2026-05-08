cmake_minimum_required(VERSION 3.20)

project(chapter_09_memory_model_and_namespaces LANGUAGES CXX)

add_executable(chapter_09_memory_model_and_namespaces src/main.cpp)
target_compile_features(chapter_09_memory_model_and_namespaces PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_09_memory_model_and_namespaces PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_09_memory_model_and_namespaces PRIVATE -Wall -Wextra -Wpedantic)
endif()
