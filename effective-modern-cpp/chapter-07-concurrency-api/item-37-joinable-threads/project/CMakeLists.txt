cmake_minimum_required(VERSION 3.20)

    project(emcpp_item_37_joinable_threads LANGUAGES CXX)

find_package(Threads REQUIRED)

    add_executable(emcpp_item_37_joinable_threads src/main.cpp)
    target_compile_features(emcpp_item_37_joinable_threads PRIVATE cxx_std_20)

target_link_libraries(emcpp_item_37_joinable_threads PRIVATE Threads::Threads)

    if(MSVC)
      target_compile_options(emcpp_item_37_joinable_threads PRIVATE /W4 /permissive-)
    else()
      target_compile_options(emcpp_item_37_joinable_threads PRIVATE -Wall -Wextra -Wpedantic)
    endif()
