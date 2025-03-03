# @copyright 2020 Robert Bosch GmbH. All rights reserved.

# source header files (in CMake 3.23+ we can use FILE_SET for this)
# added solely for IDE support, does not affect compilation
target_sources(${target_name} PRIVATE
    json_memory.h
    json_parser.h
    json_parser_array.h
    json_parser_base.h
    json_parser_factory.h
    json_parser_keywords.h
    json_parser_number.h
    json_parser_object.h
    json_parser_string.h
    json_parser_value.h
    json_parser_whitespace.h
)

# source files
# this is required for compilation
target_sources(${target_name} PRIVATE
    json_parser.cpp
    json_parser_array.cpp
    json_parser_base.cpp
    json_parser_factory.cpp
    json_parser_keywords.cpp
    json_parser_number.cpp
    json_parser_object.cpp
    json_parser_string.cpp
    json_parser_value.cpp
    json_parser_whitespace.cpp
)
