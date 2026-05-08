cmake_minimum_required(VERSION 3.20)

project(project_04_classes_and_raii LANGUAGES CXX)

add_executable(project_04_classes_and_raii src/main.cpp)
target_compile_features(project_04_classes_and_raii PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(project_04_classes_and_raii PRIVATE /W4 /permissive-)
else()
  target_compile_options(project_04_classes_and_raii PRIVATE -Wall -Wextra -Wpedantic)
endif()
