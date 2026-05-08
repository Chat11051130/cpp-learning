cmake_minimum_required(VERSION 3.20)

project(emcpp_item_01_template_type_deduction LANGUAGES CXX)

add_executable(emcpp_item_01_template_type_deduction src/main.cpp)
target_compile_features(emcpp_item_01_template_type_deduction PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_01_template_type_deduction PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_01_template_type_deduction PRIVATE -Wall -Wextra -Wpedantic)
endif()
