# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        KeyValueStorage_UT
    SRC
        KeyValueStorage_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/per/key_value_storage.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/ara/per/key_value_storage.cpp
)
