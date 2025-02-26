# @copyright 2022 Robert Bosch GmbH. All rights reserved.

data_vrte_ut(
    NAME
        MakeSharedNothrow_UT
    SRC
        MakeSharedNothrow_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/memory/memory_resource.h
        ${PROJECT_SOURCE_DIR}/source/memory/make_shared.h
)
