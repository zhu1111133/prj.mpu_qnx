# @copyright 2022 Robert Bosch GmbH. All rights reserved.

create_ut(
    NAME 
        json_input_interface_UT
    SRC
        json_input_interface_UT.cpp
    TESTED_FILES
        "${VRTE_JSON_SOURCE_DIR}/source/json/json_input_interface.cpp"
)
