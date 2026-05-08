cmake_minimum_required(VERSION 3.20)

project(emcpp_item_17_special_member_functions LANGUAGES CXX)

add_executable(emcpp_item_17_special_member_functions src/main.cpp)
target_compile_features(emcpp_item_17_special_member_functions PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_17_special_member_functions PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_17_special_member_functions PRIVATE -Wall -Wextra -Wpedantic)
endif()
