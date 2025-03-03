# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        ccrc_factory_UT
    SRC
        ccrc_factory_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/utils/ccrc_factory.cpp
        Stub_ccrc.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/utils/ccrc_factory.cpp
)
