# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        VersionChecker_UT
    SRC
        VersionChecker_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/persistency/VersionChecker.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/persistency/VersionChecker.cpp
)
