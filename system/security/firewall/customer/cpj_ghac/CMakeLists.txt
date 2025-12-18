# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
project(SecurityFirewall_CPJ_Ghac)

set(FILES_TO_INSTALL
    "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf"
)

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug")
    message(INFO "CPJ Ghac firewall config for develop version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_dev.conf")
else()
    message(INFO " firewall config for release version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_release.conf")
endif()
set(SEC_INSTALL_PATH "$ENV{SRC_INSTALL_DIR}/etc")
set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc")

add_custom_target(
    copy_firewall_conf ALL
    COMMAND ${CMAKE_COMMAND} -E copy ${FILES_TO_INSTALL} ${SEC_INSTALL_PATH}/pf.conf
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${SEC_INSTALL_PATH}/pf_bosch.conf
    COMMAND ${CMAKE_COMMAND} -E copy ${FILES_TO_INSTALL} ${QNX_INSTALL_PATH}/pf.conf
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_bosch.conf
    COMMENT "Copying pf.conf to both ${SEC_INSTALL_PATH}/pf.conf and ${QNX_INSTALL_PATH}/pf.conf"
)
