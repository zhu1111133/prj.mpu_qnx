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
    NAME triggeroutstatemachineimpl_UT
    SOURCES
        triggeroutstatemachineimpl_UT.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_impl.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_interface_impl.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
)
