# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        serializer_UT
    SRC
        serializer_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/utils/serializer.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/utils/serializer.cpp
)
