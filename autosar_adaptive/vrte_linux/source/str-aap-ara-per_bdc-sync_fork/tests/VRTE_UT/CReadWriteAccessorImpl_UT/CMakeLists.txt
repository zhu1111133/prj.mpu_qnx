# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        CReadWriteAccessorImpl_UT
    SRC
        CReadWriteAccessorImpl_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/per/read_write_accessor_impl.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/ara/per/read_write_accessor_impl.cpp
)
