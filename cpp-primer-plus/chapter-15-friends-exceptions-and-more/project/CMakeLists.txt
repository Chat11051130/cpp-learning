cmake_minimum_required(VERSION 3.20)

project(chapter_15_friends_exceptions_and_more LANGUAGES CXX)

add_executable(chapter_15_friends_exceptions_and_more src/main.cpp)
target_compile_features(chapter_15_friends_exceptions_and_more PRIVATE cxx_std_20)

if(MSVC)
  target_compile_options(chapter_15_friends_exceptions_and_more PRIVATE /W4 /permissive-)
else()
  target_compile_options(chapter_15_friends_exceptions_and_more PRIVATE -Wall -Wextra -Wpedantic)
endif()
