cmake_minimum_required(VERSION 3.20)

project(emcpp_item_30_perfect_forwarding_failure_cases LANGUAGES CXX)

add_executable(emcpp_item_30_perfect_forwarding_failure_cases src/main.cpp)
target_compile_features(emcpp_item_30_perfect_forwarding_failure_cases PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(emcpp_item_30_perfect_forwarding_failure_cases PRIVATE /W4 /permissive-)
else()
  target_compile_options(emcpp_item_30_perfect_forwarding_failure_cases PRIVATE -Wall -Wextra -Wpedantic)
endif()
