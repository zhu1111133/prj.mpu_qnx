#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

add_library(exm-mock-lib SHARED
    ProcessStateClient.cpp
    ProcessDataBaseClient.cpp
)

target_include_directories(exm-mock-lib
    PRIVATE 
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/ar_21_11
        ${PROJECT_SOURCE_DIR}/tests/framework/exm-plugin/source
        ${EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIRS}
)

target_link_directories(exm-mock-lib
    PRIVATE 
        vrte::core-types
        ipc
        timers
        logging
        ted-utils
        ${OS_SPECIFIC_LIBS}
)

install(
    TARGETS exm-mock-lib
    DESTINATION lib
    COMPONENT package_test_bt
)