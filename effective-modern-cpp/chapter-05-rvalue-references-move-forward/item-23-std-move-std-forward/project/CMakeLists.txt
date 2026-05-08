cmake_minimum_required(VERSION 3.20)

project(emcpp_item_23_std_move_std_forward LANGUAGES CXX)

add_executable(emcpp_item_23_std_move_std_forward src/main.cpp)
target_compile_features(emcpp_item_23_std_move_std_forward PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_23_std_move_std_forward PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_23_std_move_std_forward PRIVATE -Wall -Wextra -Wpedantic)
endif()
