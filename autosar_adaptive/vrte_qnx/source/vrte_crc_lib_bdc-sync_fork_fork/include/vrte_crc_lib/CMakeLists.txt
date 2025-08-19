# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# include header files (in CMake 3.23+ we can use FILE_SET for this)
# added solely for IDE support, does not affect compilation
target_sources(${target_name} PRIVATE
    Crc.h
    Crc_Cfg.h
    Std_Types.h
)
