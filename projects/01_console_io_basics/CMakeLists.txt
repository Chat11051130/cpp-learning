cmake_minimum_required(VERSION 3.20)

project(project_01_console_io_basics LANGUAGES CXX)

add_executable(project_01_console_io_basics src/main.cpp)
target_compile_features(project_01_console_io_basics PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(project_01_console_io_basics PRIVATE /W4 /permissive-)
else()
  target_compile_options(project_01_console_io_basics PRIVATE -Wall -Wextra -Wpedantic)
endif()
