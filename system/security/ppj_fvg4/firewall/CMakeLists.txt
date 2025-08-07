
project(SecFirewall)

set(FILES_TO_INSTALL 
    "${CMAKE_CURRENT_SOURCE_DIR}/pf.conf"
)

if("$ENV{RB_BUILD_TYPE}" STREQUAL "debug")
    message(INFO " firewall config for develop version")
    set(FIRWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_dev.conf")
else()
    message(INFO " firewall config for release version")
    set(FIRWALL_SOURCE_FILE "${CMAKE_CURRENT_SOURCE_DIR}/pf_release.conf")
endif()
set(SEC_INSTALL_PATH "$ENV{SRC_INSTALL_DIR}/etc")

add_custom_target(
    copy_firewall_conf ALL
    COMMAND ${CMAKE_COMMAND} -E copy ${FILES_TO_INSTALL} ${SEC_INSTALL_PATH}/pf.conf
    COMMAND ${CMAKE_COMMAND} -E copy ${FIRWALL_SOURCE_FILE} ${SEC_INSTALL_PATH}/pf_bosch.conf
    COMMENT "Copying pf.conf to the directory: ${SEC_INSTALL_PATH}/pf.conf"
)
