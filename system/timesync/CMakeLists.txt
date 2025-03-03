# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

message(STATUS "########################################################################")
message(STATUS "#          This project for swupdate                                   # ")
message(STATUS "########################################################################")
################################################################################
## CMake minimum version
################################################################################
cmake_minimum_required(VERSION 3.12)

################################################################################
## Setup project
################################################################################
project(timesync)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})

if(POLICY CMP0079)
  cmake_policy(SET CMP0079 NEW)
endif()
################################################################################
## Separate platform
################################################################################
message("CUSTOMER_TIMESYNC:${CUSTOMER_TIMESYNC}")
if("${CUSTOMER_TIMESYNC}" MATCHES "zeekr_qnx")
    set(PLATFORM_VAR "J6M")
    message("platform is J6M")
else()
    set(PLATFORM_VAR "J6E")
    message("platform is J6E")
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
option(ENABLE_AUTOSAR "Enable AUTOSAR" ON)
option(ENABLE_BUILD_IN_PROJ "ENABLE BUILDIN_PROJ" OFF)
option(ENABLE_HR_LIB "ENABLE ENABLE_HR_LIB" ON)

if ("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
    message(STATUS "CMAKE_SOURCE_DIR=${CMAKE_SOURCE_DIR}")
    message(STATUS "CMAKE_BINARY_DIR=${CMAKE_BINARY_DIR}")
    message(SEND_ERROR "In-source builds are not allowed.")
endif ()

set(TARGET_PLATFORMS_OS "aarch64" CACHE STRING "Specify the build platform (x86_64, aarch64)")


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
# include(${PROJ_ROOT}/cmake/Utility.cmake)
include(${PROJ_ROOT}/cmake/AutoSar-Config.cmake)
include(${PROJ_ROOT}/cmake/Horizon-Config.cmake)

message(STATUS "ENABLE_BUILD_IN_PROJ=${ENABLE_BUILD_IN_PROJ}")

if (ENABLE_BUILD_IN_PROJ)

    set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_linux/${TARGET_ARCHITECTURE}/prebuilds/sdk/ CACHE STRING "vrte sdk root path")
    set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool/ CACHE STRING "vrte tool path")
    set(ARXML_INTERFACE_ROOT_PATH ${PROJ_ROOT}/../../customers/jetour/vrte_cfg/j6e_single_machine/interfaces/)
    set(ARXML_EXECUTABLE_ROOT_PATH ${PROJ_ROOT}/../../customers/jetour/vrte_cfg/j6e_single_machine/executable/)
    set(ARXML_DEPLOY_ROOT_PATH ${PROJ_ROOT}/../../customers/jetour/vrte_cfg/instances/)
    
    set(J6E_SDK_PATH ${PROJ_ROOT}/../../chipcode/j6e_sdk)
    set(DRIVE_UPDATE_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/linux_${TARGET_PLATFORMS_OS}/libHBre/)
    set(DRIVE_UPDATE_DEV_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/linux_${TARGET_PLATFORMS_OS}/libHBre/)

else(ENABLE_BUILD_IN_PROJ)

    if(("${CMAKE_SYSTEM_NAME}" MATCHES "Linux"))
        set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_linux/${TARGET_ARCHITECTURE}/prebuilds/sdk/ CACHE STRING "vrte sdk root path")
        set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool/ CACHE STRING "vrte tool path")
        set(ARXML_INTERFACE_ROOT_PATH ${PROJ_ROOT}/../../customers/jetour/vrte_cfg/j6e_single_machine/interfaces/)
        set(ARXML_EXECUTABLE_ROOT_PATH ${PROJ_ROOT}/../../customers/jetour/vrte_cfg/j6e_single_machine/executable/)
        set(ARXML_DEPLOY_ROOT_PATH ${PROJ_ROOT}/../../customers/jetour/vrte_cfg/instances/)
        set(J6E_SDK_PATH ${PROJ_ROOT}/../../chipcode/j6e_sdk)
        
        set(DRIVE_UPDATE_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/linux_${TARGET_PLATFORMS_OS}/libHBre/)
        set(DRIVE_UPDATE_DEV_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/linux_${TARGET_PLATFORMS_OS}/libHBre/)
    else()
        if("${PLATFORM_VAR}" MATCHES "J6E")
            message("J6E jetour_qnx") 
            set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_qnx/prebuilds/${TARGET_PLATFORMS_OS}/sdk/ CACHE STRING "vrte sdk root path")
            set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool_r2408_qnx8/ CACHE STRING "vrte tool path")
            set(ARXML_INTERFACE_ROOT_PATH ${PROJ_ROOT}/../../customers/jetour_qnx/vrte_cfg/j6e_single_machine/interfaces)
            set(ARXML_EXECUTABLE_ROOT_PATH ${PROJ_ROOT}/../../customers/jetour_qnx/vrte_cfg/j6e_single_machine/executable/)
            set(ARXML_DEPLOY_ROOT_PATH ${PROJ_ROOT}/../../customers/jetour_qnx/vrte_cfg/instances/)
            set(J6E_SDK_PATH ${PROJ_ROOT}/../../chipcode/j6e_sdk_qnx)
            
            set(DRIVE_UPDATE_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/qnx_${TARGET_PLATFORMS_OS}/libHBre/)
            set(DRIVE_UPDATE_DEV_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/qnx_${TARGET_PLATFORMS_OS}/libHBre/)
        else()
            message("J6M zeekr_qnx") 
            set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_qnx/prebuilds/${TARGET_PLATFORMS_OS}/sdk/ CACHE STRING "vrte sdk root path")
            set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool_r2408_qnx8/ CACHE STRING "vrte tool path")
            set(ARXML_INTERFACE_ROOT_PATH ${PROJ_ROOT}/../../customers/zeekr_qnx/vrte_cfg/j6e_single_machine/interfaces)
            set(ARXML_EXECUTABLE_ROOT_PATH ${PROJ_ROOT}/../../customers/zeekr_qnx/vrte_cfg/j6e_single_machine/executable/)
            set(ARXML_DEPLOY_ROOT_PATH ${PROJ_ROOT}/../../customers/zeekr_qnx/vrte_cfg/instances/)
            set(J6E_SDK_PATH ${PROJ_ROOT}/../../chipcode/j6e_sdk_qnx)
            
            set(DRIVE_UPDATE_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/qnx_${TARGET_PLATFORMS_OS}/libHBre/)
            set(DRIVE_UPDATE_DEV_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/qnx_${TARGET_PLATFORMS_OS}/libHBre/)
        endif()

    endif()
endif(ENABLE_BUILD_IN_PROJ)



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
    set(CMAKE_CXX_STANDARD 14)
endif(ENABLE_AUTOSAR)

if (ENABLE_BUILD_IN_PROJ)
    if (${TARGET_PLATFORMS_OS} STREQUAL "aarch64")
        set(QNX FALSE)
        add_definitions(-DLINUX_AARCH64)

    elseif (${TARGET_PLATFORMS_OS} STREQUAL "x86_64")
        set(LINUX_X86_64 TRUE)
        set(QNX FALSE)
        add_definitions(-DLINUX_X86_64)
        set(ENABLE_HR_LIB OFF)
    endif ()

    message(STATUS "########################################################################")
    message(STATUS "#       This project build by timesync script ${TARGET_PLATFORMS_OS}   # ")
    message(STATUS "########################################################################")

else (ENABLE_BUILD_IN_PROJ)
    set(QNX FALSE)
    add_definitions(-DLINUX_AARCH64)
    message(STATUS "########################################################################")
    message(STATUS "#       This project build by submodule of w3-up1-bsw-vrte  # ")
    message(STATUS "########################################################################")

endif (ENABLE_BUILD_IN_PROJ)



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
endif (ENABLE_BUILD_APP)

# add_subdirectory(src/utils/)

if (ENABLE_BUILD_TEST)
    message(STATUS ENABLE_BUILD_TEST=${ENABLE_BUILD_TEST})
    add_subdirectory(examples)
endif (ENABLE_BUILD_TEST)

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
