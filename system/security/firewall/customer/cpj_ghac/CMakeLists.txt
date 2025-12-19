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

message(STATUS "CPJ Ghac Customer-Specific Firewall Configuration")

set(FILES_TO_INSTALL 
    "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf"
)

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug")
    message(INFO " CPJ Ghac firewall config for develop version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_dev.conf")
    # If customer dev config doesn't exist, fallback to customer main config
    if(NOT EXISTS "${FIREWALL_SOURCE_FILE}")
        message(INFO "CPJ Ghac dev config not found, using main config such as pf.conf")
        set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf")
    endif()
else()
    message(INFO " CPJ Ghac firewall config for release version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_release.conf")
    # If customer release config doesn't exist, fallback to customer main config
    if(NOT EXISTS "${FIREWALL_SOURCE_FILE}")
        message(INFO "CPJ Ghac release config not found, using main config such as pf.conf")
        set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf")
    endif()
endif()

# Set HR_TOP_DIR if not provided by environment
if(NOT DEFINED ENV{HR_TOP_DIR} OR "$ENV{HR_TOP_DIR}" STREQUAL "")
    set(HR_TOP_DIR "${ROOT_PROJECT_PATH}/chipcode/j6b_sdk")
    message(STATUS "HR_TOP_DIR not set, using default: ${HR_TOP_DIR}")
else()
    set(HR_TOP_DIR "$ENV{HR_TOP_DIR}")
    message(STATUS "Using HR_TOP_DIR from environment: ${HR_TOP_DIR}")
endif()

set(QNX_INSTALL_PATH "${HR_TOP_DIR}/install/etc")

# Ensure target directory exists
add_custom_command(
    OUTPUT ${QNX_INSTALL_PATH}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${QNX_INSTALL_PATH}
    COMMENT "Creating install directory: ${QNX_INSTALL_PATH}"
)

add_custom_target(
    copy_firewall_conf ALL
    DEPENDS ${QNX_INSTALL_PATH}
    COMMAND ${CMAKE_COMMAND} -E copy ${FILES_TO_INSTALL} ${QNX_INSTALL_PATH}/pf.conf
    COMMENT "Copying CPJ Ghac firewall configuration: ${FILES_TO_INSTALL} to ${QNX_INSTALL_PATH}/pf.conf"
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_bosch.conf
    COMMENT "Copying CPJ Ghac firewall configuration: ${FIREWALL_SOURCE_FILE} to ${QNX_INSTALL_PATH}/pf_bosch.conf"
)
