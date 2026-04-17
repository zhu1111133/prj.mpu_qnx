# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
project(SecurityFirewall_CPJ_Nissan)

message(STATUS "CPJ Nissan Customer-Specific Firewall Configuration")

set(FILES_TO_INSTALL 
    "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf"
)

set(PROJECT_VARIANT "$ENV{PROJECT_VARIANT}")
message(STATUS "Security firewall config for nissan - PROJECT_VARIANT: ${PROJECT_VARIANT}")
if(NOT DEFINED PROJECT_VARIANT OR PROJECT_VARIANT STREQUAL "")
    set(PROJECT_VARIANT "l42p")  # Default variant to l42p
    message(STATUS " CPJ Nissan project variant not found, defaulting to: ${PROJECT_VARIANT}")
endif()

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug")
    message(INFO " CPJ Nissan firewall config for develop version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_dev_${PROJECT_VARIANT}.conf")
    # If customer dev config doesn't exist, fallback to customer main config
    if(NOT EXISTS "${FIREWALL_SOURCE_FILE}")
        message(INFO " CPJ Nissan dev config not found, using main config such as pf.conf")
        set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf")
    endif()
else()
    message(INFO " CPJ Nissan firewall config for release version")
    set(FIREWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_release_${PROJECT_VARIANT}.conf")
    # If customer release config doesn't exist, fallback to customer main config
    if(NOT EXISTS "${FIREWALL_SOURCE_FILE}")
        message(INFO " CPJ Nissan release config not found, using main config such as pf.conf")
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
    COMMENT "Copying CPJ Nissan firewall configuration: ${FILES_TO_INSTALL} to ${QNX_INSTALL_PATH}/pf.conf"
    COMMAND ${CMAKE_COMMAND} -E copy ${FIREWALL_SOURCE_FILE} ${QNX_INSTALL_PATH}/pf_bosch.conf
    COMMENT "Copying CPJ Nissan firewall configuration: ${FIREWALL_SOURCE_FILE} to ${QNX_INSTALL_PATH}/pf_bosch.conf"
)
