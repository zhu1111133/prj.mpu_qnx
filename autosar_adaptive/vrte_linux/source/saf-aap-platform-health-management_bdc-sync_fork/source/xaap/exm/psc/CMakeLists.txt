# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

# WARNING: This dummy make is to be removed from this repository after EXM package for process-client headers are 
# available.

add_library(exm-database-client-stub OBJECT
    IProcessDataBaseClient.cpp
)

add_library(exm-state-client-stub OBJECT
    IProcessStateClient.cpp
)

target_include_directories(exm-database-client-stub 
    PUBLIC 
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
)

target_include_directories(exm-state-client-stub 
    PUBLIC 
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
)
