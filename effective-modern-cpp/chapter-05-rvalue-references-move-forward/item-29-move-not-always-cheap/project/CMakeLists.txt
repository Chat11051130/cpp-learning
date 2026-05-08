cmake_minimum_required(VERSION 3.20)

project(emcpp_item_29_move_not_always_cheap LANGUAGES CXX)

add_executable(emcpp_item_29_move_not_always_cheap src/main.cpp)
target_compile_features(emcpp_item_29_move_not_always_cheap PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_29_move_not_always_cheap PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_29_move_not_always_cheap PRIVATE -Wall -Wextra -Wpedantic)
endif()
