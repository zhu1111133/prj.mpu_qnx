# @copyright 2022 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        json_parser_number_UT
    SRC
        json_parser_number_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_number.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_base.cpp
)
