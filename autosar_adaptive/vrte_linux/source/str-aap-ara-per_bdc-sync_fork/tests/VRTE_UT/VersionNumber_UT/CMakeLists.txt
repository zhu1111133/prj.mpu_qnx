# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        VersionNumber_UT
    SRC
        VersionNumber_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/update_and_install/VersionNumber.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/update_and_install/VersionNumber.cpp
)
