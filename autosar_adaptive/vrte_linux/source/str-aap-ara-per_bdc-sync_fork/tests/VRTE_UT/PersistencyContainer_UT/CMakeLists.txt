# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        PersistencyContainer_UT
    SRC
        PersistencyContainer_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/persistency/persistency_container.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/persistency/persistency_container.cpp
)
