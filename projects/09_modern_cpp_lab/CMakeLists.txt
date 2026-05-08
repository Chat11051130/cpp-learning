cmake_minimum_required(VERSION 3.20)

project(project_09_modern_cpp_lab LANGUAGES CXX)

add_executable(project_09_modern_cpp_lab src/main.cpp)
target_compile_features(project_09_modern_cpp_lab PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(project_09_modern_cpp_lab PRIVATE /W4 /permissive-)
else()
  target_compile_options(project_09_modern_cpp_lab PRIVATE -Wall -Wextra -Wpedantic)
endif()
