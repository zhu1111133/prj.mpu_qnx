#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    NAME
        diagnosticconversationplugin_UT
    SOURCES
        diagnosticconversationplugin_UT.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/diagnostic_conversation/diagnosticconversationplugin.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/diagnostic_conversation/diagnosticconversationproxyimpl.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/diagnostic_conversation
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
    CTC_INI_FILE "${CTC_INI_FILE}"
)
