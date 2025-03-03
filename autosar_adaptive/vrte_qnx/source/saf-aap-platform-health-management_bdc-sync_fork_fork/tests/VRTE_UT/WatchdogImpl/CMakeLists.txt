#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

#Mention the cmake version dependency.
cmake_minimum_required (VERSION 3.8.2)

phm_ut(NAME WatchdogImpl_UT
    SRC_FILE WatchdogImpl_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/watchdog/WatchdogImpl.cpp
    INCLUDES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/watchdog
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    )
