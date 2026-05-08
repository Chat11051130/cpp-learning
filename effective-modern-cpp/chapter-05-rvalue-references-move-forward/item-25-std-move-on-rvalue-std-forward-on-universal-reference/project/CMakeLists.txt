cmake_minimum_required(VERSION 3.20)

project(emcpp_item_25_move_forward_refs LANGUAGES CXX)

add_executable(emcpp_item_25_move_forward_refs src/main.cpp)
target_compile_features(emcpp_item_25_move_forward_refs PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_25_move_forward_refs PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_25_move_forward_refs PRIVATE -Wall -Wextra -Wpedantic)
endif()
