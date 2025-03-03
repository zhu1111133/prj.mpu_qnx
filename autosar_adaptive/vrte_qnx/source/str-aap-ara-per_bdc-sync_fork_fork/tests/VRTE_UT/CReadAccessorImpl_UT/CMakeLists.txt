# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        CReadAccessorImpl_UT
    SRC
        CReadAccessorImpl_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/per/read_accessor_impl.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/ara/per/read_accessor_impl.cpp
)
