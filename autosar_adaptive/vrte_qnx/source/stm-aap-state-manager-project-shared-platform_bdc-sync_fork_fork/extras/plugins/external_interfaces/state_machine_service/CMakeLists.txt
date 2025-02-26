#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Generate COM API proxy
vrteb_generate_comapi(
    SERVICE            ara.sm.statemachineservice
    FLATTEN_NAMESPACE  ON
    OUTDIR             ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB       statemachineservice-comapi-skeleton
    MANUAL_DEP         TRUE
    ARXML              ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-required-port-sms.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-sms.arxml
    FTL_PATH           ${COM_FTL_DIR}
    TOOL_OPTIONS       -d
)

add_plugin(
    TARGET          rb-sm-plugin-if-state-machine-service
    TYPE            MODULE
    SOURCES         state_machine_service_impl.cpp
                    state_machine_service_plugin.cpp
                    state_machine_service_interface_impl.cpp
    LIBRARIES       statemachineservice-comapi-skeleton

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
