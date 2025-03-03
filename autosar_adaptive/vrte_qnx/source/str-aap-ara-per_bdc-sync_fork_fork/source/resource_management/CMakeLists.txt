# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ${target_name}
    PRIVATE
    size_observer.h
)

# source files
target_sources(
    ${target_name}
    PRIVATE
    size_observer.cpp
)
