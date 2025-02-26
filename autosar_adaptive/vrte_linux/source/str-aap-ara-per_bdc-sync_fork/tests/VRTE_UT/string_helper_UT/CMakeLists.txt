# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        string_helper_UT
    SRC
        string_helper_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/utils/string_helper.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/utils/string_helper.cpp
)
