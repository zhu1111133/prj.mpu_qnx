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

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug")
    message(INFO "firewall config for develop version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_dev.conf")
else()
    message(INFO "firewall config for release version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_release.conf")
    message(INFO "firewall config for plant use case release version")
    set(FIREWALL_PLANT_SOURCE_FILE "${ROOT_PROJECT_PATH}/system/security/firewall/platform/pf_plant.conf")
endif()
set(SEC_INSTALL_PATH "$ENV{SRC_INSTALL_DIR}/etc")
set(QNX_INSTALL_PATH "$ENV{HR_TOP_DIR}/install/etc")

add_custom_target(
    copy_firewall_conf ALL
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_bosch.conf
    COMMENT "Copying pf_bosch.conf to ${QNX_INSTALL_PATH}/pf_bosch.conf"
)

# Only add the plant firewall copy if the variable is set
if(DEFINED FIREWALL_PLANT_SOURCE_FILE)
    add_custom_command(
        TARGET copy_firewall_conf POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_PLANT_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_plant.conf
        COMMENT "Copying pf_plant.conf to ${QNX_INSTALL_PATH}/pf_plant.conf"
    )
endif()
