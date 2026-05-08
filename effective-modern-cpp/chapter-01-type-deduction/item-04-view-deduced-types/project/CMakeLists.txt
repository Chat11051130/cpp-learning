cmake_minimum_required(VERSION 3.20)

project(emcpp_item_04_view_deduced_types LANGUAGES CXX)

add_executable(emcpp_item_04_view_deduced_types src/main.cpp)
target_compile_features(emcpp_item_04_view_deduced_types PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_04_view_deduced_types PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_04_view_deduced_types PRIVATE -Wall -Wextra -Wpedantic)
endif()
