cmake_minimum_required(VERSION 3.20)

project(emcpp_item_34_prefer_lambdas_to_bind LANGUAGES CXX)

add_executable(emcpp_item_34_prefer_lambdas_to_bind src/main.cpp)
target_compile_features(emcpp_item_34_prefer_lambdas_to_bind PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_34_prefer_lambdas_to_bind PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_34_prefer_lambdas_to_bind PRIVATE -Wall -Wextra -Wpedantic)
endif()
