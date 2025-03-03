# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        AraPerApi_UT
    SRC
        AraPerApi_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/per/persistency_api.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/ara/per/persistency_api.cpp
)
