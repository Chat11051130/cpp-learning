cmake_minimum_required(VERSION 3.25)

project(chapter05_control_flow_io_inspector LANGUAGES CXX)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type for single-configuration generators." FORCE)
endif()

add_executable(chapter05_control_flow_io_inspector
    src/main.cpp
    src/control_flow_report.cpp
)

target_compile_features(chapter05_control_flow_io_inspector
    PRIVATE
        cxx_std_20
)

set_target_properties(chapter05_control_flow_io_inspector
    PROPERTIES
        CXX_EXTENSIONS OFF
)

target_include_directories(chapter05_control_flow_io_inspector
    PRIVATE
        include
)

target_compile_definitions(chapter05_control_flow_io_inspector
    PRIVATE
        CHAPTER05_BUILD_CONFIGURATION="$<CONFIG>"
        "$<$<CONFIG:Debug>:CHAPTER05_DEBUG_CONFIGURATION=1>"
        "$<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>,$<CONFIG:MinSizeRel>>:CHAPTER05_RELEASE_CONFIGURATION=1>"
)

if(MSVC)
    target_compile_options(chapter05_control_flow_io_inspector
        PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /EHsc
    )
else()
    target_compile_options(chapter05_control_flow_io_inspector
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()

enable_testing()

add_test(
    NAME chapter05_control_flow_io_inspector_runs
    COMMAND chapter05_control_flow_io_inspector
)
