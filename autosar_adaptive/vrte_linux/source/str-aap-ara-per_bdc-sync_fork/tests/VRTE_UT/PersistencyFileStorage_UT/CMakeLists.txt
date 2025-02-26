# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        PersistencyFileStorage_UT
    SRC
        PersistencyFileStorage_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/persistency/persistency_file_storage.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/persistency/persistency_file_storage.cpp
)
