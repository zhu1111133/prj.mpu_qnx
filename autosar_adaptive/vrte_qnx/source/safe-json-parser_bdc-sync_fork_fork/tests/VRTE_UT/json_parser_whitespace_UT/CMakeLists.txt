# @copyright 2019 Robert Bosch GmbH. All rights reserved.

create_ut(
    NAME
        json_parser_whitespace_UT
    SRC
        json_parser_whitespace_UT.cpp
    TESTED_FILES
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_whitespace.cpp"
)
