# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
project(SecurityFirewall_CPJ_Isuzu)

message(STATUS "CPJ Isuzu Customer-Specific Firewall Configuration")

set(FILES_TO_INSTALL 
    "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf"
)

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug")
    message(INFO " CPJ Isuzu firewall config for develop version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_dev.conf")
    # If customer dev config doesn't exist, fallback to customer main config
    if(NOT EXISTS "${FIREWALL_SOURCE_FILE}")
        message(INFO "CPJ Isuzu dev config not found, using main config such as pf.conf")
        set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf")
    endif()
else()
    message(INFO " CPJ Isuzu firewall config for release version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_release.conf")
    # If customer release config doesn't exist, fallback to customer main config
    if(NOT EXISTS "${FIREWALL_SOURCE_FILE}")
        message(INFO "CPJ Isuzu release config not found, using main config such as pf.conf")
        set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf")
    endif()
endif()

set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc")

add_custom_target(
    copy_firewall_conf ALL
    COMMAND ${CMAKE_COMMAND} -E copy ${FILES_TO_INSTALL} ${QNX_INSTALL_PATH}/pf.conf
    COMMENT "Copying CPJ Isuzu firewall configuration: ${FILES_TO_INSTALL} to ${QNX_INSTALL_PATH}/pf.conf"
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_bosch.conf
    COMMENT "Copying CPJ Isuzu firewall configuration: ${FIREWALL_SOURCE_FILE} to ${QNX_INSTALL_PATH}/pf_bosch.conf"
)
