cmake_minimum_required(VERSION 3.20)

project(emcpp_item_31_avoid_default_capture_modes LANGUAGES CXX)

add_executable(emcpp_item_31_avoid_default_capture_modes src/main.cpp)
target_compile_features(emcpp_item_31_avoid_default_capture_modes PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_31_avoid_default_capture_modes PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_31_avoid_default_capture_modes PRIVATE -Wall -Wextra -Wpedantic)
endif()
