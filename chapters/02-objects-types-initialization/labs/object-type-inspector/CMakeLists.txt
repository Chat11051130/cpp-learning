cmake_minimum_required(VERSION 3.25)

project(chapter02_object_type_inspector LANGUAGES CXX)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type for single-configuration generators." FORCE)
endif()

add_executable(chapter02_object_type_inspector
    src/main.cpp
    src/object_report.cpp
)

target_compile_features(chapter02_object_type_inspector
    PRIVATE
        cxx_std_20
)

set_target_properties(chapter02_object_type_inspector
    PROPERTIES
        CXX_EXTENSIONS OFF
)

target_include_directories(chapter02_object_type_inspector
    PRIVATE
        include
)

target_compile_definitions(chapter02_object_type_inspector
    PRIVATE
        CHAPTER02_BUILD_CONFIGURATION="$<CONFIG>"
        "$<$<CONFIG:Debug>:CHAPTER02_DEBUG_CONFIGURATION=1>"
        "$<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>,$<CONFIG:MinSizeRel>>:CHAPTER02_RELEASE_CONFIGURATION=1>"
)

if(MSVC)
    target_compile_options(chapter02_object_type_inspector
        PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /EHsc
    )
else()
    target_compile_options(chapter02_object_type_inspector
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()

enable_testing()

add_test(
    NAME chapter02_object_type_inspector_runs
    COMMAND chapter02_object_type_inspector
)
