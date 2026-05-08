cmake_minimum_required(VERSION 3.20)

project(emcpp_item_08_nullptr LANGUAGES CXX)

add_executable(emcpp_item_08_nullptr src/main.cpp)
target_compile_features(emcpp_item_08_nullptr PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_08_nullptr PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_08_nullptr PRIVATE -Wall -Wextra -Wpedantic)
endif()
