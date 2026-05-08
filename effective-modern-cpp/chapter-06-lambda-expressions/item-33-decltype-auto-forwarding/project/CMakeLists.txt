cmake_minimum_required(VERSION 3.20)

project(emcpp_item_33_decltype_auto_forwarding LANGUAGES CXX)

add_executable(emcpp_item_33_decltype_auto_forwarding src/main.cpp)
target_compile_features(emcpp_item_33_decltype_auto_forwarding PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_33_decltype_auto_forwarding PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_33_decltype_auto_forwarding PRIVATE -Wall -Wextra -Wpedantic)
endif()
