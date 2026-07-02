add_library(cpp_fundamental_options INTERFACE)

target_compile_features(cpp_fundamental_options
    INTERFACE
        cxx_std_20
)

if(MSVC)
    target_compile_options(cpp_fundamental_options
        INTERFACE
            /W4
            /permissive-
            /Zc:__cplusplus
            /EHsc
    )
else()
    target_compile_options(cpp_fundamental_options
        INTERFACE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()
