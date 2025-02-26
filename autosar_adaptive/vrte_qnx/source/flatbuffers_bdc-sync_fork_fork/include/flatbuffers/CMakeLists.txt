# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# include header files (in CMake 3.23+ we can use FILE_SET for this)
# added solely for IDE support, does not affect compilation
target_sources(${target_name} PRIVATE
    base.h
    flatbuffers.h
    stl_emulation.h
    vrte.h
)
