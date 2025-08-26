# @copyright 2022 Robert Bosch GmbH. All rights reserved.

create_ut(
    NAME
        DefaultDeleteNothrow_UT
    SRC
        DefaultDeleteNothrow_UT.cpp
    TESTED_FILES
        "${VRTE_FLATCFG_SOURCE_DIR}/source/flatcfg/memory_resource.h"
)
