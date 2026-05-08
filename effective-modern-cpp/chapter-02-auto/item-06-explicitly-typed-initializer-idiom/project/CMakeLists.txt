cmake_minimum_required(VERSION 3.20)

project(emcpp_item_06_explicitly_typed_initializer_idiom LANGUAGES CXX)

add_executable(emcpp_item_06_explicitly_typed_initializer_idiom src/main.cpp)
target_compile_features(emcpp_item_06_explicitly_typed_initializer_idiom PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_06_explicitly_typed_initializer_idiom PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_06_explicitly_typed_initializer_idiom PRIVATE -Wall -Wextra -Wpedantic)
endif()
