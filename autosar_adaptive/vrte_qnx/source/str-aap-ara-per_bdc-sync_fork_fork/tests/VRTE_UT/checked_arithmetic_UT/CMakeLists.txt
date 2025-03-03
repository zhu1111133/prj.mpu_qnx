# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        checked_arithmetic_UT
    SRC
        checked_arithmetic_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/utils/checked_arithmetic.h
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/utils/checked_arithmetic.h
)
