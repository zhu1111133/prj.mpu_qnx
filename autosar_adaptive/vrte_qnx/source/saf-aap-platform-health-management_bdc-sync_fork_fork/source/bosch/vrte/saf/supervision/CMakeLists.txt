# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

# ################################
# Build supervision library
# ################################
add_library(supervision OBJECT
    Alive.cpp
    Deadline.cpp
    Logical.cpp
    ICheckpointSupervision.cpp
    ISupervision.cpp
    Local.cpp
    Global.cpp
    ProcessStateTracker.cpp)

target_include_directories(supervision 
    PUBLIC
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
)

target_link_libraries(supervision 
    PUBLIC
        recoverynotify
)
