cmake_minimum_required(VERSION 3.20)

project(emcpp_item_27_universal_ref_alternatives LANGUAGES CXX)

add_executable(emcpp_item_27_universal_ref_alternatives src/main.cpp)
target_compile_features(emcpp_item_27_universal_ref_alternatives PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_27_universal_ref_alternatives PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_27_universal_ref_alternatives PRIVATE -Wall -Wextra -Wpedantic)
endif()
