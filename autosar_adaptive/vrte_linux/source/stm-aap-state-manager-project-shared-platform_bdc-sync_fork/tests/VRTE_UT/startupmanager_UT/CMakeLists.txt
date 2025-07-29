#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    NAME
        startupmanager_UT
    SOURCES
        startupmanager_UT.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/sm/startupmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/persistency/persistencyhandler.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/ara/per/mock_persistency.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PER_LIB_INCLUDE_DIRS}

    CTC_INI_FILE "${CTC_INI_FILE}"
)
