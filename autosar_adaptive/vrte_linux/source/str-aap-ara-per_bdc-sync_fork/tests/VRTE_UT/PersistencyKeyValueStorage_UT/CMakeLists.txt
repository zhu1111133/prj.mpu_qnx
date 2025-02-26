# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        PersistencyKeyValueStorage_UT
    SRC
        PersistencyKeyValueStorage_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/persistency/persistency_keyvalue_storage.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/persistency/persistency_keyvalue_storage.cpp
)
