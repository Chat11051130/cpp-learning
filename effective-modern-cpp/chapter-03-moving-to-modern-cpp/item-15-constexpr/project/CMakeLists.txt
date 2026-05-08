cmake_minimum_required(VERSION 3.20)

project(emcpp_item_15_constexpr LANGUAGES CXX)

add_executable(emcpp_item_15_constexpr src/main.cpp)
target_compile_features(emcpp_item_15_constexpr PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_15_constexpr PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_15_constexpr PRIVATE -Wall -Wextra -Wpedantic)
endif()
