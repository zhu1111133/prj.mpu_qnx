# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# create interface target that is automatically linked to all tests
# this is solely so that IDEs understand that these are source files
# include directories are set in test creation
add_library(${test_target_name}-include INTERFACE)

# add include directory paths
target_include_directories(${test_target_name}-include INTERFACE
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
)

# require C++14 as minimum
target_compile_features(${test_target_name}-include INTERFACE
    cxx_std_17
)

# add all subdirectories
add_subdirectory(tests)
