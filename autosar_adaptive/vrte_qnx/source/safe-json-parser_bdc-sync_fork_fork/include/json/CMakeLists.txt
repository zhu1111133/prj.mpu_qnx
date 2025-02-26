# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# include header files (in CMake 3.23+ we can use FILE_SET for this)
# added solely for IDE support, does not affect compilation
target_sources(${target_name} PRIVATE
    json_input_interface.h
    json_input_istream.h
    json_parser_interface.h
    json_storer_interface.h
    json_types.h
)
