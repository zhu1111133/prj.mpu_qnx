#===============================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------
# Copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#===============================================================================

phm_ut(NAME Logical_UT
    SRC_FILE 
        Logical_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/ifexm/ProcessState.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/Logical.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ICheckpointSupervision.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ISupervision.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/ifexm/ProcessCfg.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    )
