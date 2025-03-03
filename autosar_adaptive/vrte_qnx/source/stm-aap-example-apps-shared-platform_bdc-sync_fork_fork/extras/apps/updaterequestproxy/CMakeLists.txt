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

set(UPDATEREQUEST_ARXML ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-update_request.arxml)

vrteb_generate_comapi(
    SERVICE           ara.sm.update_request.updaterequest
    FLATTEN_NAMESPACE OFF
    MANUAL_DEP        TRUE
    OUTDIR            ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB      updaterequestproxy_generated_aracom_skeleton
    PROXY_LIB         updaterequestproxy_generated_aracom_proxy
    ARXML             ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-update_request_datatypes.arxml
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_update_request.arxml
                      ${UPDATEREQUEST_ARXML}
    OTHER_TOOL_OPTIONS --ftlpath ${com-communication-manager_TEMPLATES_DIR}
)

add_executable(ara-urproxyapp main.cpp)

target_link_libraries(ara-urproxyapp
    common
    updaterequestproxy_generated_aracom_proxy
    $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
)

install(
   TARGETS ara-urproxyapp
   DESTINATION share/stm-test-apps/bin/
   COMPONENT ara-urproxyapp
   PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
