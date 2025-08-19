# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

add_library(exm-database-client-mock-lib-sct OBJECT
    ProcessDataBaseClient.cpp
)

add_library(exm-state-client-mock-lib-sct OBJECT
    ProcessStateClient.cpp
)

target_include_directories(exm-database-client-mock-lib-sct 
    PUBLIC 
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
        ${EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIRS}
)

target_include_directories(exm-state-client-mock-lib-sct 
    PUBLIC 
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
)
