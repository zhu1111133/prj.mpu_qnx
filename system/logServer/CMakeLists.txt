# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

message(STATUS "########################################################################")
message(STATUS "#          This project for logServer                                   # ")
message(STATUS "########################################################################")

################################################################################
## CMake minimum version
################################################################################
cmake_minimum_required(VERSION 3.12)

################################################################################
## Setup project
################################################################################
project(logserver)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})

if(POLICY CMP0079)
  cmake_policy(SET CMP0079 NEW)
endif()

################################################################################
## Setup CMake behaviour
################################################################################
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_COLOR_MAKEFILE ON)

option(ENABLE_BUILD_TEST "Enable EXAMPLE" OFF)
option(ENABLE_GTEST "Enable GTEST" OFF)
option(ENABLE_DEBUG "Enable Print" ON)
option(ENABLE_BUILD_APP "Enable build App" ON)
option(ENABLE_BUILD_UTIL "Enable build Utils" ON)
option(ENABLE_AUTOSAR "Enable AUTOSAR" ON)
option(ENABLE_BUILD_IN_PROJ "ENABLE BUILDIN_PROJ" OFF)
option(ENABLE_HR_LIB "ENABLE ENABLE_HR_LIB" ON)
option(ENABLE_3RDPARTY_ZIP "ENABLE_3RDPARTY_ZIP" OFF)

if ("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
    message(STATUS "CMAKE_SOURCE_DIR=${CMAKE_SOURCE_DIR}")
    message(STATUS "CMAKE_BINARY_DIR=${CMAKE_BINARY_DIR}")
    message(SEND_ERROR "In-source builds are not allowed.")
endif ()

################################################################################
## Set build type
################################################################################
if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING
            "Choose build type: Debug, Release, RelWithDebInfo, MinSizeRel" FORCE)
endif ()

################################################################################
## Include specific CMake modules
################################################################################
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(${PROJ_ROOT}/cmake/Utility.cmake)
include(cmake/Project-Config.cmake)

# update PLATFORM_VAR
set_project_info()
# update TARGET_PLATFORMS_OS
set_target_platforms_os()
# update VRTE_SDK_ROOT/VRTE_TOOL_ROOT/ARXML_INTERFACE_ROOT_PATH/ARXML_EXECUTABLE_ROOT_PATH
set_vrte_path()
# update INSTALL_PATH_ROOT
set_install_path()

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

################################################################################
## platform os specific
################################################################################
if (ENABLE_AUTOSAR)
    add_definitions(-DENABLE_AUTOSAR)
    include(${PROJ_ROOT}/cmake/AutoSar-Config.cmake)
else(ENABLE_AUTOSAR)
    set(CMAKE_CXX_STANDARD 17)
endif(ENABLE_AUTOSAR)


################################################################################
## Build directories
################################################################################
set(LIBRARY_OUTPUT_PATH ${PROJECT_BINARY_DIR}/lib)
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin/)

################################################################################
## Build directories
################################################################################

message(STATUS ENABLE_BUILD_APP=${ENABLE_BUILD_APP})

if (ENABLE_BUILD_APP)
    add_subdirectory(src/app/)
    add_subdirectory(tests/client)
endif (ENABLE_BUILD_APP)

if (ENABLE_BUILD_TEST)
    message(STATUS ENABLE_BUILD_TEST=${ENABLE_BUILD_TEST})
    add_subdirectory(examples)
endif (ENABLE_BUILD_TEST)

if (ENABLE_BUILD_UTIL)
    message(STATUS ENABLE_BUILD_UTIL=${ENABLE_BUILD_UTIL})
    add_subdirectory(src/utils/)
endif(ENABLE_BUILD_UTIL)

add_subdirectory(3rdparty)

message(STATUS "CMAKE_INCLUDE_PATH=${CMAKE_INCLUDE_PATH}")
if("${PLATFORM_VAR}" MATCHES "J6E" OR "${PLATFORM_VAR}" MATCHES "J6M")
    file(MAKE_DIRECTORY $ENV{DEPLOY_LOG_DIR}/ASW)
    file(MAKE_DIRECTORY $ENV{DEPLOY_LOG_DIR}/BSW)
    if(("${CMAKE_SYSTEM_NAME}" MATCHES "Linux"))
        execute_process(COMMAND ln -s /log/BSW $ENV{DEPLOY_LOG_DIR}/ASW/tmp)
    endif()
    file(COPY conf/dlt_logstorage.conf DESTINATION $ENV{DEPLOY_LOG_DIR}/ASW)
    install(FILES conf/dlt_logstorage.conf DESTINATION opt/app/logServer)
    install(FILES conf/dlt.conf DESTINATION opt/vrte/dev-aap-dlt/etc)
    if("${CUSTOMER_LOGSERVER}" MATCHES "zeekr_qnx")
        install(FILES conf/gwcfg_tc3xx/dlt_gateway.conf DESTINATION opt/vrte/dev-aap-dlt/etc)
    else()
        install(FILES conf/gwcfg_base/dlt_gateway.conf DESTINATION opt/vrte/dev-aap-dlt/etc)
    endif()
elseif("${PLATFORM_VAR}" MATCHES "ORIN")
    install(FILES conf/dlt_logstorage.conf DESTINATION  ${INSTALL_PATH_ROOT}/opt/app/logServer)
    install(FILES conf/dlt.conf DESTINATION ${INSTALL_PATH_ROOT}/opt/vrte/dev-aap-dlt/etc)
    install(FILES conf/gwcfg_fsi/dlt_gateway.conf DESTINATION  ${INSTALL_PATH_ROOT}/opt/vrte/dev-aap-dlt/etc)
endif()

if (ENABLE_DEBUG)

    set(CMAKE_VERBOSE_MAKEFILE ON)
    add_definitions(-DDEBUG)
    get_cmake_property(_variableNames VARIABLES)
   foreach (_variableName ${_variableNames})
       message(STATUS "${_variableName}=${${_variableName}}")
   endforeach ()
endif (ENABLE_DEBUG)

################################################################################
## Generate export targets
################################################################################
