# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# source header files (in CMake 3.23+ we can use FILE_SET for this)
# added solely for IDE support, does not affect compilation
target_sources(${test_target_name}-include PRIVATE
    fc_info.h
    fs_helper.h
)
