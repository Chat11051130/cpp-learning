cmake_minimum_required(VERSION 3.20)

    project(emcpp_item_40_atomic_vs_volatile LANGUAGES CXX)

find_package(Threads REQUIRED)

    add_executable(emcpp_item_40_atomic_vs_volatile src/main.cpp)
    target_compile_features(emcpp_item_40_atomic_vs_volatile PRIVATE cxx_std_20)

target_link_libraries(emcpp_item_40_atomic_vs_volatile PRIVATE Threads::Threads)

    if(MSVC)
      target_compile_options(emcpp_item_40_atomic_vs_volatile PRIVATE /W4 /permissive-)
    else()
      target_compile_options(emcpp_item_40_atomic_vs_volatile PRIVATE -Wall -Wextra -Wpedantic)
    endif()
