cmake_minimum_required(VERSION 3.20)

project(project_07_template_lab LANGUAGES CXX)

add_executable(project_07_template_lab src/main.cpp)
target_compile_features(project_07_template_lab PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(project_07_template_lab PRIVATE /W4 /permissive-)
else()
  target_compile_options(project_07_template_lab PRIVATE -Wall -Wextra -Wpedantic)
endif()
