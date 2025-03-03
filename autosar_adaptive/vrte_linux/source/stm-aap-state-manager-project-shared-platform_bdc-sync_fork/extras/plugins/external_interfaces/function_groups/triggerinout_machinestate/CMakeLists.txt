#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# call the vrteb_fs_cli generator
vrteb_generate_comapi(
    SERVICE            ara.sm.machine_state.triggerinout_statemachinestate
    FLATTEN_NAMESPACE  ON
    MANUAL_DEP         TRUE
    OUTDIR             ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB       comapi_triggerinout_statemachinestate_skel
    ARXML              ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-provided-port-triggerinout_machinestate.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerinout-statemachinestate.arxml
                       ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
    FTL_PATH           ${COM_FTL_DIR}
)

add_plugin(
    TARGET          rb-sm-plugin-if-fg-machinefg
    TYPE            SHARED
    SOURCES         triggerinout_machinestatefgplugin.cpp
    INCLUDE_DIRS    ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/function_groups/triggerinoutgeneric
    LIBRARIES       comapi_triggerinout_statemachinestate_skel

    FORCE_STATIC                ${BUILD_STATIC_LIBS}
    FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
    GENERATE_MAPFILE            ${GENERATE_MAPFILE}
)
