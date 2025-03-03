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
    SERVICE           ara.nm.networkstate
    FLATTEN_NAMESPACE OFF
    MANUAL_DEP        TRUE
    OUTDIR            ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB      ara_nm_networkstate
    ARXML             ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_network_state_mock.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_network_state.arxml
    OTHER_TOOL_OPTIONS --ftlpath ${com-communication-manager_TEMPLATES_DIR}
)

add_executable(ara-netapp main.cpp)

target_link_libraries(ara-netapp
    common
    ara_nm_networkstate
    $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
)

install(
   TARGETS ara-netapp 
   DESTINATION share/stm-test-apps/bin/
   COMPONENT ara-netapp 
   PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
