# @copyright 2022 Robert Bosch GmbH. All rights reserved.

create_ut(
    NAME
        MemoryResource_UT
    SRC
        MemoryResource_UT.cpp
    TESTED_FILES
        "${VRTE_FLATCFG_SOURCE_DIR}/source/flatcfg/memory_resource.h"
)
