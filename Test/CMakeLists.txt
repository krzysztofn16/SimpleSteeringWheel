cmake_minimum_required(VERSION 3.16)
project(test_physics C)

# Add test source files
add_executable(test_physics
    test_physics.c
    ../Core/Src/app_system_variables.c
    ../Core/Src/drive_physics.c
)

# Add include paths
target_include_directories(test_physics PRIVATE
    ../Core/Inc
)

# Code coverage flags (optional)
target_compile_options(test_physics PRIVATE -Wall -fprofile-arcs -ftest-coverage)
target_link_options(test_physics PRIVATE -fprofile-arcs -ftest-coverage)

# Output executable to a separate folder
set_target_properties(test_physics PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/testbin
)