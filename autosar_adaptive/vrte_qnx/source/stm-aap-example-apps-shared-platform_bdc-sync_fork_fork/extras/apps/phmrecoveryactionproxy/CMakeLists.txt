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
    SERVICE           xaap.vrte.saf.recovery.supervision.recoveryaction
    FLATTEN_NAMESPACE OFF
    MANUAL_DEP        TRUE
    OUTDIR            ${CMAKE_BINARY_DIR}/_gen
    SKELETON_LIB      phmrecoveryactionproxy_generated_aracom_skeleton
    PROXY_LIB         phmrecoveryactionproxy_generated_aracom_proxy
    ARXML             ${PROJECT_SOURCE_DIR}/arxml/RecoveryAction.arxml
                      ${PROJECT_SOURCE_DIR}/arxml/UserOfRecoveryAction.arxml
    OTHER_TOOL_OPTIONS --ftlpath ${com-communication-manager_TEMPLATES_DIR}
)

add_executable(ara-phmapp main.cpp)

target_link_libraries(ara-phmapp
    common
    phmrecoveryactionproxy_generated_aracom_proxy
    $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
)

install(
   TARGETS ara-phmapp
   DESTINATION share/stm-test-apps/bin/
   COMPONENT ara-phmapp
   PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
