# @copyright 2022 Robert Bosch GmbH. All rights reserved.

# source header files (in CMake 3.23+ we can use FILE_SET for this)
# added solely for IDE support, does not affect compilation
target_sources(${target_name} PRIVATE
    VersionInfo_LibrbJsonParser.h
)

# source files
# this is required for compilation
target_sources(${target_name} PRIVATE
    VersionInfo_LibrbJsonParser.cpp
)
