cmake_minimum_required(VERSION 3.20)

project(project_00_toolchain_check LANGUAGES CXX)

add_executable(project_00_toolchain_check src/main.cpp)
target_compile_features(project_00_toolchain_check PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(project_00_toolchain_check PRIVATE /W4 /permissive-)
else()
  target_compile_options(project_00_toolchain_check PRIVATE -Wall -Wextra -Wpedantic)
endif()
