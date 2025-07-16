# @copyright 2022 Robert Bosch GmbH. All rights reserved.

create_ut(
    NAME
        json_parser_number_UT
    SRC
        json_parser_number_UT.cpp
    TESTED_FILES
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_number.cpp"
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_base.cpp"
)
