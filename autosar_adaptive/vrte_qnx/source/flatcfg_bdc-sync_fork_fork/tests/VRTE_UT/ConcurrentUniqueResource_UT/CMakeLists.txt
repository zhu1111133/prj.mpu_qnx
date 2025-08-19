# @copyright 2022 Robert Bosch GmbH. All rights reserved.

create_ut(
    NAME
        ConcurrentUniqueResource_UT
    SRC
        ConcurrentUniqueResource_UT.cpp
    TESTED_FILES
        "${VRTE_FLATCFG_SOURCE_DIR}/source/flatcfg/memory_resource.h"
)
