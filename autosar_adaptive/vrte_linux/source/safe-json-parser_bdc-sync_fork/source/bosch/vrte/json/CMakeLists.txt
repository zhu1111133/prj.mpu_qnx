# @copyright 2020 Robert Bosch GmbH. All rights reserved.

target_sources(
    rb-json-parser
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/json_parser_array.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/json_parser_base.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/json_parser.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/json_parser_factory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/json_parser_keywords.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/json_parser_number.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/json_parser_object.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/json_parser_string.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/json_parser_value.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/json_parser_whitespace.cpp
)
