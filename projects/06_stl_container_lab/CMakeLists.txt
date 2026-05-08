cmake_minimum_required(VERSION 3.20)

project(project_06_stl_container_lab LANGUAGES CXX)

add_executable(project_06_stl_container_lab src/main.cpp)
target_compile_features(project_06_stl_container_lab PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(project_06_stl_container_lab PRIVATE /W4 /permissive-)
else()
  target_compile_options(project_06_stl_container_lab PRIVATE -Wall -Wextra -Wpedantic)
endif()
