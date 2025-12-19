# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
project(SecurityFirewall)

set(FILES_TO_INSTALL
    "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf"
)

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug")
    message(INFO " firewall config for develop version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_dev.conf")
else()
    message(INFO " firewall config for release version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_release.conf")
endif()
# Set HR_TOP_DIR if not provided by environment
if(NOT DEFINED ENV{HR_TOP_DIR} OR "$ENV{HR_TOP_DIR}" STREQUAL "")
    set(HR_TOP_DIR "${ROOT_PROJECT_PATH}/chipcode/j6b_sdk")
    message(STATUS "HR_TOP_DIR not set, using default: ${HR_TOP_DIR}")
else()
    set(HR_TOP_DIR "$ENV{HR_TOP_DIR}")
    message(STATUS "Using HR_TOP_DIR from environment: ${HR_TOP_DIR}")
endif()

set(SEC_INSTALL_PATH "$ENV{SRC_INSTALL_DIR}/etc")
set(QNX_INSTALL_PATH "${HR_TOP_DIR}/install/etc")

# Ensure target directories exist
add_custom_command(
    OUTPUT ${QNX_INSTALL_PATH} ${SEC_INSTALL_PATH}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${QNX_INSTALL_PATH}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${SEC_INSTALL_PATH}
    COMMENT "Creating install directories: ${QNX_INSTALL_PATH} and ${SEC_INSTALL_PATH}"
)

add_custom_target(
    copy_firewall_conf ALL
    DEPENDS ${QNX_INSTALL_PATH} ${SEC_INSTALL_PATH}
    COMMAND ${CMAKE_COMMAND} -E copy ${FILES_TO_INSTALL} ${SEC_INSTALL_PATH}/pf.conf
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${SEC_INSTALL_PATH}/pf_bosch.conf
    COMMAND ${CMAKE_COMMAND} -E copy ${FILES_TO_INSTALL} ${QNX_INSTALL_PATH}/pf.conf
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_bosch.conf
    COMMENT "Copying pf.conf to both ${SEC_INSTALL_PATH}/pf.conf and ${QNX_INSTALL_PATH}/pf.conf"
)
