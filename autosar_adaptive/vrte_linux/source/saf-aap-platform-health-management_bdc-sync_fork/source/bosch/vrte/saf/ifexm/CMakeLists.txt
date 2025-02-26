# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

add_library(ifexm OBJECT
    ProcessState.cpp
    ProcessStateReader.cpp
)

target_link_libraries(ifexm 
    PUBLIC
        exm-state-client-stub
)

target_include_directories(ifexm 
    PUBLIC 
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
)
