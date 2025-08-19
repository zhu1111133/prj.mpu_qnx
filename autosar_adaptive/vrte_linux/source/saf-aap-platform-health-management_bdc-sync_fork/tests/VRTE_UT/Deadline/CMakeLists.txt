#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
cmake_minimum_required (VERSION 3.8.2)

phm_ut(NAME Deadline_UT
    SRC_FILE 
        Deadline_UT.cpp
        ${CMAKE_SOURCE_DIR}/source/bosch/vrte/saf/timers/TimeConversion.cpp
    TESTED_FILES 
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/Deadline.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ICheckpointSupervision.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ISupervision.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    )
