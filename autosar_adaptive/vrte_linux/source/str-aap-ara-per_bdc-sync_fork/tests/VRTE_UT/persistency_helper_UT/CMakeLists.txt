# @copyright 2022 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        persistency_helper_UT
    SRC
        persistency_helper_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/utils/persistency_helper.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/utils/persistency_helper.cpp
)
