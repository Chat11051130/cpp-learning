cmake_minimum_required(VERSION 3.25)

project(chapter03_type_literal_inspector LANGUAGES CXX)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type for single-configuration generators." FORCE)
endif()

add_executable(chapter03_type_literal_inspector
    src/main.cpp
    src/type_literal_report.cpp
)

target_compile_features(chapter03_type_literal_inspector
    PRIVATE
        cxx_std_20
)

set_target_properties(chapter03_type_literal_inspector
    PROPERTIES
        CXX_EXTENSIONS OFF
)

target_include_directories(chapter03_type_literal_inspector
    PRIVATE
        include
)

target_compile_definitions(chapter03_type_literal_inspector
    PRIVATE
        CHAPTER03_BUILD_CONFIGURATION="$<CONFIG>"
        "$<$<CONFIG:Debug>:CHAPTER03_DEBUG_CONFIGURATION=1>"
        "$<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>,$<CONFIG:MinSizeRel>>:CHAPTER03_RELEASE_CONFIGURATION=1>"
)

if(MSVC)
    target_compile_options(chapter03_type_literal_inspector
        PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /EHsc
    )
else()
    target_compile_options(chapter03_type_literal_inspector
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()

enable_testing()

add_test(
    NAME chapter03_type_literal_inspector_runs
    COMMAND chapter03_type_literal_inspector
)
