# @copyright 2023 Robert Bosch GmbH. All rights reserved.

# header files (in CMake 3.23+ we can use FILE_SET for this)
target_sources(
    ara-per-test
    PRIVATE
    flatbuffers.h
    vrte.h
)
