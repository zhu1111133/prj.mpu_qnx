# @copyright 2022 Robert Bosch GmbH. All rights reserved.

create_ut(
    NAME
        json_parser_factory_UT
    SRC
        json_parser_factory_UT.cpp
    TESTED_FILES
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_factory.cpp"
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_base.cpp"
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_number.cpp"
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_string.cpp"
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_whitespace.cpp"
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_keywords.cpp"
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_value.cpp"
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_array.cpp"
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_parser_object.cpp"
)
