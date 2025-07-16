#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DUNITTEST_MAIN_TO_FUNCTION")

#TODO Remove version info, signal handler and timespec helper cpp file once mocks are available
phm_ut(NAME rb-phmd_UT
    SRC_FILE 
        rb-phmd_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/daemon/VersionInfo_RbPhmd.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/daemon/rb-phmd.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api
    INCLUDES
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/source
    )
