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
    NAME    fsmdefaultfgplugin_UT
    SOURCES fsmdefaultfgplugin_UT.cpp
            ${PROJECT_SOURCE_DIR}/extras/plugins/fgm/fsmdefaultfg/fsmdefaultfgplugin.cpp
    INCLUDE_DIRS
            ${PROJECT_SOURCE_DIR}/include
            ${PROJECT_SOURCE_DIR}/extras/plugins/fgm/fsmdefaultfg
            ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
    LIBRARIES fsmdefaultfg
    CTC_INI_FILE "${CTC_INI_FILE}"
)
