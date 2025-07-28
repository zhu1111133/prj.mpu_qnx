#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Generate COM API proxy
vrteb_generate_comapi(
    SERVICE            ara.sm.triggerout_statemachine
    FLATTEN_NAMESPACE  ON
    OUTDIR             ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB       triggerout_statemachine-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-provided-port-triggerout_statemachine.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout-statemachine.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
    FTL_PATH           ${COM_FTL_DIR}
    TOOL_OPTIONS       -d
)

add_plugin(
    TARGET          rb-sm-plugin-if-trigger-out-state-machine
    TYPE            MODULE
    SOURCES         trigger_out_state_machine_impl.cpp
                    trigger_out_state_machine_interface_impl.cpp
                    trigger_out_state_machine_plugin.cpp
    LIBRARIES       triggerout_statemachine-comapi-skeleton

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
