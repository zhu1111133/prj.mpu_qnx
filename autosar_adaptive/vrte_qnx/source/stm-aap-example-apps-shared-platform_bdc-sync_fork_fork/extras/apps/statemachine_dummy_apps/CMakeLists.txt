# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

macro(create_process_X base_name num)
    add_executable(${base_name}${num} process_X.cpp)
    
    target_link_libraries(${base_name}${num}
        common
        $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
    )

    install(
    TARGETS ${base_name}${num}
    DESTINATION share/stm-test-apps/bin/
    COMPONENT ${base_name}${num}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

endmacro()

create_process_X(process_FG 1)
create_process_X(process_FG 2)
create_process_X(process_FG 3)