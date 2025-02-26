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
    IProcessStateClient.cpp
    IProcessDataBaseClient.cpp
)

target_include_directories(exm-mock-lib
    PRIVATE 
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include/ar_21_11
        ${PROJECT_SOURCE_DIR}/tests/framework/exm-plugin/source
)

target_link_directories(exm-mock-lib
    PRIVATE 
        vrte::core-types
        ipc
        ifappl_common
        timers
        logging
        ted-utils
)

install(
    TARGETS exm-mock-lib
    DESTINATION lib
    COMPONENT package_test_bt
)