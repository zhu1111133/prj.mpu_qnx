# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
project(SecurityFirewall_CPJ_Chery)
get_filename_component(REPO_ROOT_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../../.." ABSOLUTE)

message(STATUS "CPJ Chery Customer-Specific Firewall Configuration")

set(FILES_TO_INSTALL 
    "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf"
)

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug")
    message(INFO " CPJ Chery firewall config for develop version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_dev.conf")
    # If customer dev config doesn't exist, fallback to customer main config
    if(NOT EXISTS "${FIREWALL_SOURCE_FILE}")
        message(INFO "CPJ Chery dev config not found, using main config such as pf.conf")
        set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf")
    endif()
else()
    message(INFO " CPJ Chery firewall config for release version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_release.conf")
    # If customer release config doesn't exist, fallback to customer main config
    if(NOT EXISTS "${FIREWALL_SOURCE_FILE}")
        message(INFO "CPJ Chery release config not found, using main config such as pf.conf")
        set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf")
    endif()
endif()

# Plant firewall file used by IFS image packaging.
set(FIREWALL_PLANT_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/../../platform/pf_plant.conf")
if(NOT EXISTS "${FIREWALL_PLANT_SOURCE_FILE}")
    message(WARNING "Plant firewall config not found at ${FIREWALL_PLANT_SOURCE_FILE}, using ${FIREWALL_SOURCE_FILE}")
    set(FIREWALL_PLANT_SOURCE_FILE "${FIREWALL_SOURCE_FILE}")
endif()

# Prefer build-provided HR_TOP_DIR; otherwise derive from repository root.
if(DEFINED ENV{HR_TOP_DIR} AND NOT "$ENV{HR_TOP_DIR}" STREQUAL "")
    set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc")
    message(STATUS "Using HR_TOP_DIR from environment: $ENV{HR_TOP_DIR}")
else()
    set(QNX_INSTALL_PATH "${REPO_ROOT_PATH}/chipcode/j6b_sdk/install/etc")
    message(STATUS "HR_TOP_DIR not set, using fallback install path: ${QNX_INSTALL_PATH}")
endif()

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
    COMMENT "Copying CPJ Chery firewall configuration: ${FILES_TO_INSTALL} to ${QNX_INSTALL_PATH}/pf.conf"
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_bosch.conf
    COMMENT "Copying CPJ Chery firewall configuration: ${FIREWALL_SOURCE_FILE} to ${QNX_INSTALL_PATH}/pf_bosch.conf"
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_PLANT_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_plant.conf
    COMMENT "Copying CPJ Chery plant firewall configuration: ${FIREWALL_PLANT_SOURCE_FILE} to ${QNX_INSTALL_PATH}/pf_plant.conf"
)
