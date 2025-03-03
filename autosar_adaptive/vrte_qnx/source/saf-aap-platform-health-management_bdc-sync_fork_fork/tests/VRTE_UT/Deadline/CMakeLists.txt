#=================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------
# Copyright (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=================================================================================
cmake_minimum_required (VERSION 3.8.2)

phm_ut(NAME Deadline_UT
    SRC_FILE 
        Deadline_UT.cpp
        ${CMAKE_SOURCE_DIR}/source/bosch/vrte/saf/timers/TimeConversion.cpp
    TESTED_FILES 
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/Deadline.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ICheckpointSupervision.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ISupervision.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/ifexm/ProcessState.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    )
