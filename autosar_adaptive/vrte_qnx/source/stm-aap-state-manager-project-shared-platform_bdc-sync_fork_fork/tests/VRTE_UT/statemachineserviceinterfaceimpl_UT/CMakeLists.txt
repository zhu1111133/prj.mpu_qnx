#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

stm_unittest(
    NAME
        statemachineserviceinterfaceimpl_UT
    SOURCES
        statemachineserviceinterfaceimpl_UT.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/state_machine_service
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
)
