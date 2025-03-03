# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

include(vrteb_fs_cli)

vrteb_generate_comapi(
    SERVICE           ara.sm.updateallowedservice
    FLATTEN_NAMESPACE OFF
    MANUAL_DEP        TRUE
    OUTDIR            ${CMAKE_BINARY_DIR}/_gen
    PROXY_LIB         updateallowedservice-comapi-proxy
    ARXML             ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-provided-port-update_allowed.arxml
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-update_allowed.arxml
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
    OTHER_TOOL_OPTIONS --ftlpath ${com-communication-manager_TEMPLATES_DIR}
)

add_executable(ara-updateallowed main.cpp)

target_link_libraries(ara-updateallowed
    common
    updateallowedservice-comapi-proxy
    $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
)

install(
   TARGETS ara-updateallowed
   DESTINATION share/stm-test-apps/bin/
   COMPONENT ara-updateallowed
   PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)