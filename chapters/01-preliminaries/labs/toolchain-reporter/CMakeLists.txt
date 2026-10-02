cmake_minimum_required(VERSION 3.25)

project(chapter01_toolchain_reporter LANGUAGES CXX)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type for single-configuration generators." FORCE)
endif()

add_executable(chapter01_toolchain_reporter
    src/main.cpp
    src/compiler_environment_report.cpp
    src/build_configuration_snapshot.cpp
)

target_compile_features(chapter01_toolchain_reporter
    PRIVATE
        cxx_std_20
)

set_target_properties(chapter01_toolchain_reporter
    PROPERTIES
        CXX_EXTENSIONS OFF
)

target_include_directories(chapter01_toolchain_reporter
    PRIVATE
        include
)

target_compile_definitions(chapter01_toolchain_reporter
    PRIVATE
        CHAPTER01_BUILD_CONFIGURATION="$<CONFIG>"
        "$<$<CONFIG:Debug>:CHAPTER01_DEBUG_CONFIGURATION=1>"
        "$<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>,$<CONFIG:MinSizeRel>>:CHAPTER01_RELEASE_CONFIGURATION=1>"
)

if(MSVC)
    target_compile_options(chapter01_toolchain_reporter
        PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /EHsc
    )
else()
    target_compile_options(chapter01_toolchain_reporter
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()

enable_testing()

add_test(
    NAME chapter01_toolchain_reporter_runs
    COMMAND chapter01_toolchain_reporter
)
