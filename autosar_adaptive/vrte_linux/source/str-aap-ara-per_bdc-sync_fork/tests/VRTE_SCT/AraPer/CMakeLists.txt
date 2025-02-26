# @copyright 2021 Robert Bosch GmbH. All rights reserved.

data_vrte_sct(
    NAME
        AraPer
    SRC
        AraPer.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/per/read_accessor_impl.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/per/read_write_accessor_impl.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/per/persistency_api.cpp
)
