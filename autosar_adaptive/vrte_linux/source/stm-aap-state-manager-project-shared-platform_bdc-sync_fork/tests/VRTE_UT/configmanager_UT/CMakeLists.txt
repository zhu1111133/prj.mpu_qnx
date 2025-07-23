#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    NAME
        configmanager_UT
    SOURCES
        configmanager_UT.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${PROJECT_BINARY_DIR}/flatcfg/stm_cfg
        ${flatcfg-lib_MOCK_INCLUDE_DIRS}

    CTC_INI_FILE "${CTC_INI_FILE}"
)
