# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2022-2024 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

include(vrteb_fs_cli)

vrteb_generate_comapi(
    SERVICE           ara.sm.triggerout_statemachine
    FLATTEN_NAMESPACE OFF
    MANUAL_DEP        TRUE
    OUTDIR            ${CMAKE_BINARY_DIR}/_gen
    PROXY_LIB         triggerout_statemachine-comapi-proxy
    ARXML             ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-provided-port-triggerout_statemachine.arxml
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-datatypes.arxml
                      ${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}/stm-aap-state-manager-triggerout-statemachine.arxml
    OTHER_TOOL_OPTIONS --ftlpath ${com-communication-manager_TEMPLATES_DIR}
)

macro(create_process_X base_name src)
    add_executable(${base_name} ${src})
   
    target_link_libraries(${base_name}
       common
       triggerout_statemachine-comapi-proxy
       $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
    )

    install(
        TARGETS ${base_name}
        DESTINATION share/stm-test-apps/bin/
        COMPONENT ${base_name}
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endmacro()

create_process_X(ara-triggeroutproxy-controller main.cpp)
create_process_X(ara-triggeroutproxy-agent1 main.cpp)
create_process_X(ara-triggeroutproxy-agent2 main.cpp)
create_process_X(ara-triggeroutsmproxyapp-oneshot main_oneshot.cpp)
create_process_X(ara-triggeroutsmproxyapp-oneshot-agent1 main_oneshot.cpp)
create_process_X(ara-triggeroutsmproxyapp-oneshot-agent2 main_oneshot.cpp)