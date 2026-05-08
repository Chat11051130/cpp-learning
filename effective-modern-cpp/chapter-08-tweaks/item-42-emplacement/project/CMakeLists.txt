cmake_minimum_required(VERSION 3.20)

project(emcpp_item_42_emplacement LANGUAGES CXX)

add_executable(emcpp_item_42_emplacement src/main.cpp)
target_compile_features(emcpp_item_42_emplacement PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_42_emplacement PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_42_emplacement PRIVATE -Wall -Wextra -Wpedantic)
endif()
