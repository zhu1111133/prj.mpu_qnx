# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)

set(BROKER_NAME "doip_broker")
project(${BROKER_NAME} LANGUAGES C)

add_executable(${BROKER_NAME}
    doip_broker.c
)

set_target_properties(${BROKER_NAME} PROPERTIES
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
)

target_compile_options(${BROKER_NAME} PRIVATE
    -Wall
    -Wextra
    -Wno-unused-parameter
)

if (CMAKE_SYSTEM_NAME MATCHES "QNX" OR EXISTS "$ENV{QNX_TARGET}")
    find_library(SOCKET_LIB socket)
    if(SOCKET_LIB)
        target_link_libraries(${BROKER_NAME} PRIVATE ${SOCKET_LIB})
    endif()
endif()

# Install the broker binary alongside Exe_Diag_App so that the same
# init script that owns the diag_app folder can also launch this.
vrteb_strip_debug(
    TARGET_NAME ${BROKER_NAME}
    INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/diag_app/bin
)

# Install the runtime config (VIN / EID / GID / logical_addr / reply_src_ip).
install(
    FILES ${CMAKE_CURRENT_SOURCE_DIR}/doip_broker.conf
    DESTINATION /${INSTALL_PATH}/opt/app/diag_app/etc
)
