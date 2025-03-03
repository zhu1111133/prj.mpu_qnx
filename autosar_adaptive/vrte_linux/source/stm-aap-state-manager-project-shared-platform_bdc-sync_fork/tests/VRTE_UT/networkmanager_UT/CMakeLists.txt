#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

stm_unittest(
    NAME    networkmanager_UT
    SOURCES networkmanager_UT.cpp
            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/nm/networkmanagerproject.cpp
    INCLUDE_DIRS
            ${PROJECT_SOURCE_DIR}/include
            ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
            ${PROJECT_SOURCE_DIR}/extras/plugins
            ${flatcfg-lib_MOCK_INCLUDE_DIRS}
    CTC_INI_FILE "${CTC_INI_FILE}"
)
