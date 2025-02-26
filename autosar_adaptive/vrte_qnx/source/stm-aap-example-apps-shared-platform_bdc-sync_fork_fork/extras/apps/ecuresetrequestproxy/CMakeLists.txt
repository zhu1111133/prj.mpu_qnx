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

vrteb_generate_comapi(
    SERVICE           bosch.vrte.dia.rb_diag_udsservices.ara_com.servicehandler.servicehandler
    FLATTEN_NAMESPACE OFF
    MANUAL_DEP        TRUE
    OUTDIR            ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB      ecurequestproxy_generated_aracom_skeleton
    PROXY_LIB         ecurequestproxy_generated_aracom_proxy
    ARXML             ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_MANIFEST_ARXMLS}
                      ${PROJECT_SOURCE_DIR}/arxml/stm_example_apps_required_port_ecuresetrequest.arxml
    OTHER_TOOL_OPTIONS --ftlpath ${com-communication-manager_TEMPLATES_DIR}
)

add_executable(ara-ecureqapp main.cpp)

target_link_libraries(ara-ecureqapp
    common
    ecurequestproxy_generated_aracom_proxy
    $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
)

install(
   TARGETS ara-ecureqapp
   DESTINATION share/stm-test-apps/bin/
   COMPONENT ara-ecureqapp
   PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
