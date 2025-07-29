# @copyright 2022 Robert Bosch GmbH. All rights reserved.

create_ut(
    NAME
        MakeSharedNothrow_UT
    SRC
        MakeSharedNothrow_UT.cpp
    TESTED_FILES
        "${VRTE_FLATCFG_SOURCE_DIR}/source/flatcfg/memory_resource.h"
        "${VRTE_FLATCFG_SOURCE_DIR}/source/flatcfg/make_shared.h"
)
