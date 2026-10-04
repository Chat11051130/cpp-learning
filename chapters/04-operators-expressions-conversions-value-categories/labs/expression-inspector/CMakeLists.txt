cmake_minimum_required(VERSION 3.25)

project(chapter04_expression_inspector LANGUAGES CXX)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type for single-configuration generators." FORCE)
endif()

add_executable(chapter04_expression_inspector
    src/main.cpp
    src/expression_report.cpp
)

target_compile_features(chapter04_expression_inspector
    PRIVATE
        cxx_std_20
)

set_target_properties(chapter04_expression_inspector
    PROPERTIES
        CXX_EXTENSIONS OFF
)

target_include_directories(chapter04_expression_inspector
    PRIVATE
        include
)

target_compile_definitions(chapter04_expression_inspector
    PRIVATE
        CHAPTER04_BUILD_CONFIGURATION="$<CONFIG>"
        "$<$<CONFIG:Debug>:CHAPTER04_DEBUG_CONFIGURATION=1>"
        "$<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>,$<CONFIG:MinSizeRel>>:CHAPTER04_RELEASE_CONFIGURATION=1>"
)

if(MSVC)
    target_compile_options(chapter04_expression_inspector
        PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /EHsc
    )
else()
    target_compile_options(chapter04_expression_inspector
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()

enable_testing()

add_test(
    NAME chapter04_expression_inspector_runs
    COMMAND chapter04_expression_inspector
)
