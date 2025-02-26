# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

include(vrteb_fs_cli)

set(CM_SERVICES)
set(CM_ARXMLS)
set(CM_SRC_FILES)
if(CM_ACTIVATED)
    # services
    list(APPEND CM_SERVICES ara.sm.triggerout_componentstaterequest)
    list(APPEND CM_SERVICES ara.sm.triggerout_componentstatestatus)
    # arxml files
    # ComponentStateRequest
    list(APPEND CM_ARXMLS ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout_componentstaterequest.arxml)
    list(APPEND CM_ARXMLS ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-provided-port-componentstaterequest.arxml)
    # ComponentStateStatus
    list(APPEND CM_ARXMLS ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout_componentstatestatus.arxml)
    list(APPEND CM_ARXMLS ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-required-port-componentstatestatus.arxml)
    # Source files
    list(APPEND CM_SRC_FILES componentstate.cpp)
endif()

vrteb_generate_comapi(
    SERVICE           ${CM_SERVICES}
                      bosch.vrte.sm.triggerin_generic
    FLATTEN_NAMESPACE OFF
    MANUAL_DEP        TRUE
    OUTDIR            ${CMAKE_BINARY_DIR}/_gen
    ALL_LIB           dummy_app_generated_aracom
    ARXML             ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
                      # TriggerInGeneric
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerin_generic.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_triggerin_generic.arxml
                      ${CM_ARXMLS}
    OTHER_TOOL_OPTIONS --ftlpath ${com-communication-manager_TEMPLATES_DIR}
)

add_executable(ara-exampleapp
    ${CM_SRC_FILES}
    genericproxy.cpp
    main.cpp)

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
