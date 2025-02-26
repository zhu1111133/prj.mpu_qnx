#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

stm_unittest(
    NAME
        statemachinemanager_transitiontable_UT
    SOURCES
        statemachinemanager_transitiontable_UT.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/smm/transitiontable.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/smm
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_BINARY_DIR}/flatcfg/stm_cfg
)
