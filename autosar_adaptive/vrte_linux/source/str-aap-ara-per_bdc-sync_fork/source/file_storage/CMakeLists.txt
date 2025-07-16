# @copyright 2021 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ${target_name}
    PRIVATE
    file_lock.h
    file_state_info.h
    file_storage_impl.h
)

# source files
target_sources(
    ${target_name}
    PRIVATE
    file_storage_impl.cpp
    file_state_info.cpp
    file_lock.cpp
)
