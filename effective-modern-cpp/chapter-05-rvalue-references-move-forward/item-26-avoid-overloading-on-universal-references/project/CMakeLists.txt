cmake_minimum_required(VERSION 3.20)

project(emcpp_item_26_avoid_overloading_on_universal_references LANGUAGES CXX)

add_executable(emcpp_item_26_avoid_overloading_on_universal_references src/main.cpp)
target_compile_features(emcpp_item_26_avoid_overloading_on_universal_references PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_26_avoid_overloading_on_universal_references PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_26_avoid_overloading_on_universal_references PRIVATE -Wall -Wextra -Wpedantic)
endif()
