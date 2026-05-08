cmake_minimum_required(VERSION 3.20)

project(emcpp_item_41_pass_by_value_when_copying LANGUAGES CXX)

add_executable(emcpp_item_41_pass_by_value_when_copying src/main.cpp)
target_compile_features(emcpp_item_41_pass_by_value_when_copying PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_41_pass_by_value_when_copying PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_41_pass_by_value_when_copying PRIVATE -Wall -Wextra -Wpedantic)
endif()
