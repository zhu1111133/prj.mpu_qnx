# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

include(vrteb_fs_cli)

vrteb_generate_comapi(
    SERVICE           ara.sm.default_fg.triggerinout_statedefaultfg
                      ara.sm.machine_state.triggerinout_statemachinestate
                      ara.sm.updatefg.triggerinout_stateupdatefg
    FLATTEN_NAMESPACE OFF
    MANUAL_DEP        TRUE
    OUTDIR            ${CMAKE_BINARY_DIR}/_gen
    PROXY_LIB         functiongroup_generated_aracom_proxy
    ARXML             ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
                      # MachineState
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerinout-statemachinestate.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_triggerinout_machinestate.arxml
                      # DefaultFG
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerinout-statedefaultfg.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_triggerinout_statedefaultfg.arxml
                      # UpdateFG
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerinout-stateupdatefg.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_triggerinout_stateupdatefg.arxml
    OTHER_TOOL_OPTIONS --ftlpath ${com-communication-manager_TEMPLATES_DIR}
)

add_executable(FunctionGroupProxy main.cpp)

target_link_libraries(FunctionGroupProxy
    common
    functiongroup_generated_aracom_proxy
    $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
)

install(
   TARGETS FunctionGroupProxy
   DESTINATION share/stm-test-apps/bin/
   COMPONENT FunctionGroupProxy
   PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
