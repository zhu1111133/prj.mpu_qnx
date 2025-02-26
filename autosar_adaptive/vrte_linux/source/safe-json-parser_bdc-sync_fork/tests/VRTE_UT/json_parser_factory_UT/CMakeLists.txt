# @copyright 2022 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        json_parser_factory_UT
    SRC
        json_parser_factory_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_factory.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_base.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_number.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_string.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_whitespace.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_keywords.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_value.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_array.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_object.cpp
)
