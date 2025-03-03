# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# create sca dummy executable because sca doesn't work on header files
# this target is not referenced outside of this file, and is not installed
add_executable(
    "${target_name}-sca-dummy"
    sca_dummy.cpp
)

# include directories
target_include_directories(
    "${target_name}-sca-dummy" SYSTEM PRIVATE
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
)

# change binary name so it's not the same as target name
set_target_properties(
    "${target_name}-sca-dummy" PROPERTIES
    OUTPUT_NAME "sca_dummy"
)
