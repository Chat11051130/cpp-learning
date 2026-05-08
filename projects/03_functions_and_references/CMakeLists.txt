cmake_minimum_required(VERSION 3.20)

project(project_03_functions_and_references LANGUAGES CXX)

add_executable(project_03_functions_and_references src/main.cpp)
target_compile_features(project_03_functions_and_references PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(project_03_functions_and_references PRIVATE /W4 /permissive-)
else()
  target_compile_options(project_03_functions_and_references PRIVATE -Wall -Wextra -Wpedantic)
endif()
