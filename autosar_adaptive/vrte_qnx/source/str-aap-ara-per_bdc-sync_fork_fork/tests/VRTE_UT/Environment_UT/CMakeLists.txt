# @copyright 2023 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        Environment_UT
    SRC
        Environment_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/utils/environment.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/utils/environment.cpp
)
