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
    NAME
        networkstateimplplugin_UT
    SOURCES
        networkstateimplplugin_UT.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/network_state/network_state_plugin.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/network_state/network_state_impl.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/network_state
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
    CTC_INI_FILE "${CTC_INI_FILE}"
)
