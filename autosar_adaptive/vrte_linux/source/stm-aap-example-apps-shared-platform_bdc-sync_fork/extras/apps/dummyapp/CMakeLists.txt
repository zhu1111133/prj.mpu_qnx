# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

include(vrteb_fs_cli)

vrteb_generate_comapi(
    SERVICE           ara.sm.triggerout_componentstaterequest
                      ara.sm.triggerout_componentstatestatus
                      ara.sm.default_fg.triggerinout_statedefaultfg
                      ara.sm.machine_state.triggerinout_statemachinestate
                      ara.sm.triggerout_osmstate
                      bosch.vrte.sm.triggerin_generic
    FLATTEN_NAMESPACE OFF
    MANUAL_DEP        TRUE
    OUTDIR            ${CMAKE_BINARY_DIR}/_gen
    ALL_LIB           dummy_app_generated_aracom
    ARXML             ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
                      # MachineState
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerinout-statemachinestate.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_triggerinout_machinestate.arxml
                      # DefaultFG
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerinout-statedefaultfg.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_triggerinout_statedefaultfg.arxml
                      # OSM
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout_osmstate.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_triggerout_osmstate.arxml
                      # TriggerInGeneric
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerin_generic.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_triggerin_generic.arxml
                      # ComponentStateRequest
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout_componentstaterequest.arxml
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-provided-port-componentstaterequest.arxml
                      # ComponentStateStatus
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout_componentstatestatus.arxml
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-required-port-componentstatestatus.arxml
    OTHER_TOOL_OPTIONS --ftlpath ${com-communication-manager_TEMPLATES_DIR}
)

add_executable(ara-exampleapp
    componentstate.cpp
    genericproxy.cpp
    main.cpp
    osmstateproxy.cpp
    statedefaultfgproxy.cpp
    statemachinestateproxy.cpp)

target_link_libraries(ara-exampleapp
    common
    dummy_app_generated_aracom
    $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
)

install(
   TARGETS ara-exampleapp
   DESTINATION share/stm-test-apps/bin/
   COMPONENT ara-exampleapp
   PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
