cmake_minimum_required(VERSION 3.20)

project(emcpp_item_19_shared_ptr LANGUAGES CXX)

add_executable(emcpp_item_19_shared_ptr src/main.cpp)
target_compile_features(emcpp_item_19_shared_ptr PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_19_shared_ptr PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_19_shared_ptr PRIVATE -Wall -Wextra -Wpedantic)
endif()
