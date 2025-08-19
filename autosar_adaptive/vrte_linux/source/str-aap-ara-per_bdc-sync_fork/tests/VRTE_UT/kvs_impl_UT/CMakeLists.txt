# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        kvs_impl_UT
    SRC
        kvs_impl_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/key_value_storage/kvs_impl.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/key_value_storage/kvs_impl.cpp
)
