# @copyright 2022 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        json_parser_object_UT
    SRC
        json_parser_object_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_object.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/json/json_parser_base.cpp
)
