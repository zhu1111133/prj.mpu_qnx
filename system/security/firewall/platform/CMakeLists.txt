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

set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
get_filename_component(REPO_ROOT_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../.." ABSOLUTE)
set(FIREWALL_PLANT_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_plant.conf")

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug")
    message(INFO "firewall config for develop version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_dev.conf")
else()
    message(INFO "firewall config for release version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_release.conf")
    message(INFO "firewall config for plant use case release version")
endif()

# Prefer build-provided HR_TOP_DIR; otherwise derive from repository root.
if(DEFINED ENV{HR_TOP_DIR} AND NOT "$ENV{HR_TOP_DIR}" STREQUAL "")
    set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc")
    message(STATUS "Using HR_TOP_DIR from environment: $ENV{HR_TOP_DIR}")
else()
    set(QNX_INSTALL_PATH "${REPO_ROOT_PATH}/chipcode/j6b_sdk/install/etc")
    message(STATUS "HR_TOP_DIR not set, using fallback install path: ${QNX_INSTALL_PATH}")
endif()

# Ensure target directory exists before copy.
add_custom_command(
    OUTPUT ${QNX_INSTALL_PATH}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${QNX_INSTALL_PATH}
    COMMENT "Creating install directory: ${QNX_INSTALL_PATH}"
)

add_custom_target(
    copy_firewall_conf ALL
    DEPENDS ${QNX_INSTALL_PATH}
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_bosch.conf
    COMMENT "Copying pf_bosch.conf to ${QNX_INSTALL_PATH}/pf_bosch.conf"
)

add_custom_command(
    TARGET copy_firewall_conf POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_PLANT_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_plant.conf
    COMMENT "Copying pf_plant.conf to ${QNX_INSTALL_PATH}/pf_plant.conf"
)
