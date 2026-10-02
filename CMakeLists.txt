cmake_minimum_required(VERSION 3.25)

project(
    cpp_fundamental
    VERSION 0.1.0
    DESCRIPTION "Modern C++ learning project"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/compiler-options.cmake)

add_executable(cpp_fundamental_app
    src/main.cpp
)

target_link_libraries(cpp_fundamental_app
    PRIVATE
        cpp_fundamental_options
)

enable_testing()

add_subdirectory(chapters)
add_subdirectory(tests)
