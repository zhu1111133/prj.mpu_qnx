# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

message(STATUS "########################################################################")
message(STATUS "#          This project for rb_mt                                     # ")
message(STATUS "########################################################################")

cmake_minimum_required (VERSION 3.16)

project (Exe_rbMT VERSION 0.1)
#SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -ggdb -Wall -O0")

set(HB_IPCFHAL_JSON_CONFIG ${CMAKE_CURRENT_SOURCE_DIR}/rbmt_ipcfhal_config.json)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

################################################################################
## Extract Git SHA
################################################################################
IF (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/.git)
    FIND_PACKAGE(Git)
    IF (GIT_FOUND)
        EXECUTE_PROCESS(
                COMMAND ${GIT_EXECUTABLE} rev-parse HEAD
                WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
                OUTPUT_VARIABLE "GIT_COMMIT_HASH"
                ERROR_QUIET
                OUTPUT_STRIP_TRAILING_WHITESPACE)
        MESSAGE(STATUS "Git version: ${GIT_COMMIT_HASH}")
    ELSE (GIT_FOUND)
        SET(GIT_COMMIT_HASH 0)
        MESSAGE(STATUS "Git version not found, GIT_COMMIT_HASH set to 0")
    ENDIF (GIT_FOUND)
ENDIF (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/.git)

IF (DEFINED ENV{ROOT_CUSTOMER_PATH})

  message(STATUS "ROOT_CUSTOMER_PATH=$ENV{ROOT_CUSTOMER_PATH}")

  include($ENV{ROOT_CUSTOMER_PATH}/macros.cmake)

ELSE ()

  message(FATAL_ERROR "Environment variable ROOT_CUSTOMER_PATH doesn't exist!")

ENDIF ()

AUX_SOURCE_DIRECTORY(. SRC_SOURCE)

ADD_EXECUTABLE(${PROJECT_NAME} ${SRC_SOURCE})

TARGET_COMPILE_OPTIONS(${PROJECT_NAME} PUBLIC -Wall -Wextra -Werror)

TARGET_INCLUDE_DIRECTORIES(
    ${PROJECT_NAME}
    PUBLIC
    $ENV{HR_TOP_DIR}/hbre/libipc/libipcfhal/include/
    $ENV{HR_TOP_DIR}/external/liblog/include/
)

MESSAGE(STATUS "TARGET $ENV{TARGET}")

IF ("${TARGET}" STREQUAL "QNX")
    TARGET_LINK_DIRECTORIES(
        ${PROJECT_NAME}
        PUBLIC
        $ENV{OUTPUT_HBROOTFS_DIR}/usr/lib
        $ENV{SRC_INSTALL_DIR}/lib
        $ENV{QNX_TARGET}/aarch64le/lib
        $ENV{QNX_TARGET}/aarch64le/usr/lib
    )
    TARGET_LINK_LIBRARIES(
        ${PROJECT_NAME}
        jsoncpp
        hbipcfhal
        alog
        socket
    )
ELSE()
    TARGET_LINK_LIBRARIES(
        ${PROJECT_NAME}
        $ENV{OUTPUT_TARGET_DIR}/deploy/rootfs-dev/usr/lib/aarch64-linux-gnu/libjsoncpp.so
        $ENV{OUTPUT_HBROOTFS_DIR}/usr/lib/libhbipcfhal.so
        $ENV{OUTPUT_HBROOTFS_DIR}/usr/lib/libalog.so
        pthread
    )
ENDIF()

set(CMAKE_INSTALL_PREFIX $ENV{OUT_DIR})
include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME} ARCHIVE DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${HB_IPCFHAL_JSON_CONFIG} DESTINATION ${CMAKE_INSTALL_SYSCONFDIR})
