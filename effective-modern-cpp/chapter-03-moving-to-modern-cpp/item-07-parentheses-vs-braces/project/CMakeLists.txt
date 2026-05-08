cmake_minimum_required(VERSION 3.20)

project(emcpp_item_07_parentheses_vs_braces LANGUAGES CXX)

add_executable(emcpp_item_07_parentheses_vs_braces src/main.cpp)
target_compile_features(emcpp_item_07_parentheses_vs_braces PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_07_parentheses_vs_braces PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_07_parentheses_vs_braces PRIVATE -Wall -Wextra -Wpedantic)
endif()
