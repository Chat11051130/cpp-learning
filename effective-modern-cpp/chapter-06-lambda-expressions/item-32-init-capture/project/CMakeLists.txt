cmake_minimum_required(VERSION 3.20)

project(emcpp_item_32_init_capture LANGUAGES CXX)

add_executable(emcpp_item_32_init_capture src/main.cpp)
target_compile_features(emcpp_item_32_init_capture PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_32_init_capture PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_32_init_capture PRIVATE -Wall -Wextra -Wpedantic)
endif()
