cmake_minimum_required(VERSION 3.20)

project(emcpp_item_21_make_unique_make_shared LANGUAGES CXX)

add_executable(emcpp_item_21_make_unique_make_shared src/main.cpp)
target_compile_features(emcpp_item_21_make_unique_make_shared PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_21_make_unique_make_shared PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_21_make_unique_make_shared PRIVATE -Wall -Wextra -Wpedantic)
endif()
