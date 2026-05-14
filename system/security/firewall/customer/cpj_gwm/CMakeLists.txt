# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
project(SecurityFirewall_CPJ_GWM)

message(STATUS "CPJ GWM Customer-Specific Firewall Configuration")

set(FILES_TO_INSTALL 
    "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf"
)

# pf_doip_bcast.conf has been retired. The DoIP limited-broadcast
# discovery is now handled by the doip_broker sidecar daemon
# (system/diag_app/cpj_gwm_app/doip_broker), so no rdr workaround
# is shipped or installed any longer.

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug")
    message(INFO " CPJ GWM firewall config for develop version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_dev.conf")
    # If customer dev config doesn't exist, fallback to customer main config
    if(NOT EXISTS "${FIREWALL_SOURCE_FILE}")
        message(INFO "CPJ GWM dev config not found, using main config such as pf.conf")
        set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf")
    endif()
else()
    message(INFO " CPJ GWM firewall config for release version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_release.conf")
    # If customer release config doesn't exist, fallback to customer main config
    if(NOT EXISTS "${FIREWALL_SOURCE_FILE}")
        message(INFO "CPJ GWM release config not found, using main config such as pf.conf")
        set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf")
    endif()
endif()
set(SEC_INSTALL_PATH "$ENV{SRC_INSTALL_DIR}/etc")
set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc")

add_custom_target(
    copy_firewall_conf ALL
    COMMAND ${CMAKE_COMMAND} -E copy ${FILES_TO_INSTALL} ${SEC_INSTALL_PATH}/pf.conf
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${SEC_INSTALL_PATH}/pf_bosch.conf
    COMMAND ${CMAKE_COMMAND} -E copy ${FILES_TO_INSTALL} ${QNX_INSTALL_PATH}/pf.conf
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_bosch.conf
    COMMAND ${CMAKE_COMMAND} -E remove -f ${SEC_INSTALL_PATH}/pf_doip_bcast.conf ${QNX_INSTALL_PATH}/pf_doip_bcast.conf
    COMMENT "Copying pf.conf and pf_bosch.conf to ${SEC_INSTALL_PATH} and ${QNX_INSTALL_PATH}; removing stale pf_doip_bcast.conf"
)
