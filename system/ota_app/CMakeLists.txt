# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

message(STATUS "########################################################################")
message(STATUS "#          This project for ota_app                                 # ")
message(STATUS "########################################################################")

################################################################################
## CMake minimum version
################################################################################
cmake_minimum_required(VERSION 3.13)

################################################################################
## Setup project
################################################################################
project(ota_app)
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
option(ENABLE_3RDPARTY_POCO "Enable 3rdparty POCO" ON)
option(ENABLE_3RDPARTY_LDPRELOAD "Enable 3rdparty LDPRELOAD" OFF)
option(ENABLE_ROLLBACK_TEST "Enable rollback test" OFF)
option(ENABLE_SMOON_TEST "Enable smoon test" OFF)
option(ENABLE_RECOVERY "Enable recovery app" OFF)
option(ENABLE_AUTOSAR "Enable AUTOSAR" ON)
option(ENABLE_QNX "Enable QNX" ON)
option(ENABLE_DOIP "Enable DOIP" OFF)
option(ENABLE_BUILD_IN_PROJ "ENABLE BUILDIN_PROJ" OFF)
option(ENABLE_HR_LIB "ENABLE ENABLE_HR_LIB" ON)

if ("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
    message(STATUS "CMAKE_SOURCE_DIR=${CMAKE_SOURCE_DIR}")
    message(STATUS "CMAKE_BINARY_DIR=${CMAKE_BINARY_DIR}")
    message(SEND_ERROR "In-source builds are not allowed.")
endif ()
option(ENABLE_OTA_CLONE "ENABLE ENABLE_OTA_CLONE " ON)

if (ENABLE_OTA_CLONE)
    add_compile_definitions(OTA_CLONE)
    # target_compile_definitions(your_target PRIVATE OTA_CLONE)
endif()
set(TARGET_PLATFORMS_OS "qnx_aarch64")

set(TARGET_ARCHITECTURE "aarch64")

################################################################################
## Setup project
################################################################################
project(ota_app)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})

find_package(exm-executionclient-lib REQUIRED)

################################################################################
## Include specific CMake modules
################################################################################
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(${PROJ_ROOT}/cmake/Poco-Config.cmake)
include(${PROJ_ROOT}/cmake/Utility.cmake)
include(${PROJ_ROOT}/cmake/Horizon-Config.cmake)


set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_qnx/prebuilds/${TARGET_ARCHITECTURE}/sdk/ CACHE STRING "vrte sdk root path")
set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool_qnx8/ CACHE STRING "vrte tool path")
set(ARXML_INTERFACE_ROOT_PATH ${PROJ_ROOT}/src/app/arxml/interfaces/)
set(ARXML_EXECUTABLE_ROOT_PATH ${PROJ_ROOT}/src/app/arxml/executable/)
set(ARXML_DEPLOY_ROOT_PATH ${PROJ_ROOT}/src/app/arxml/deployments/)

set(J6B_SDK_PATH ${PROJ_ROOT}/../../chipcode/j6b_sdk)
set(DRIVE_UPDATE_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/${TARGET_PLATFORMS_OS}/libHBre/)
set(DRIVE_UPDATE_DEV_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/${TARGET_PLATFORMS_OS}/libHBre/)


if(ENABLE_QNX)
    set(COM_VRTE_DIR_NAME "vrte_r2408")
    set(VRTE_SDK_DIR_NAME "vrte_qnx")
    set(CUR_PREBUILD_LIB_DIR "qnx_aarch64")
    set(J6B_SDK_NAME "j6b_sdk")
    set(QNX TRUE)
    set(ENABLE_RECOVERY "ON")
    add_definitions(-DQNX_AARCH64)
    # using vrte 2408 for qnx platform
    add_definitions(-DVRTE_VER2408)
endif(ENABLE_QNX)

message(STATUS ENABLE_GTEST=${ENABLE_GTEST})
message("CMAKE_MODULE_PATH=${CMAKE_MODULE_PATH}")
if (ENABLE_GTEST)
    include(vrteb_fs_cli)
    include(vrteb_strip_debug)
    add_subdirectory(tests)
endif (ENABLE_GTEST)

set(J6B_SDK_PATH ${PROJ_ROOT}/../../chipcode/${J6B_SDK_NAME})
set(DRIVE_UPDATE_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/${CUR_PREBUILD_LIB_DIR}/libHBre/)
set(DRIVE_UPDATE_DEV_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/${CUR_PREBUILD_LIB_DIR}/libHBre/)
#include Horizon-Config.cmake after we set J6B_SDK_PATH
include(${PROJ_ROOT}/cmake/Horizon-Config.cmake)
################################################################################
## Extract Git SHA
################################################################################
IF (EXISTS ${PROJ_ROOT}/../../.git)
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
ENDIF (EXISTS ${PROJ_ROOT}/../../.git)

################################################################################
## platform os specific
################################################################################
if (ENABLE_AUTOSAR)
    add_definitions(-DENABLE_AUTOSAR)
    include(${PROJ_ROOT}/cmake/AutoSar-Config.cmake)
else(ENABLE_AUTOSAR)
    set(CMAKE_CXX_STANDARD 17)
endif(ENABLE_AUTOSAR)



get_filename_component(TOP_PROJECT_DIR ${PROJ_ROOT}/../.. ABSOLUTE)

################################################################################
## Build directories
################################################################################
set(LIBRARY_OUTPUT_PATH ${PROJECT_BINARY_DIR}/lib)
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin/)
message(STATUS ENABLE_BUILD_APP=${ENABLE_BUILD_APP})

add_subdirectory(src/app/)
add_subdirectory(src/utils/)

if (ENABLE_3RDPARTY_POCO)
    message(STATUS ENABLE_3RDPARTY_POCO=${ENABLE_3RDPARTY_POCO})
    add_subdirectory(3rdparty/poco-1.12.4/)
endif (ENABLE_3RDPARTY_POCO)

set(GEN_SRC "${PROJECT_SOURCE_DIR}/vrte_cfg/gen")
set(GEN_DST "${CMAKE_BINARY_DIR}/gen")

if(NOT EXISTS ${GEN_DST})
    file(MAKE_DIRECTORY ${GEN_DST})
    execute_process(
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${GEN_SRC} ${GEN_DST}
        RESULT_VARIABLE COPY_RESULT
        ERROR_VARIABLE COPY_ERROR
    )
    if(NOT COPY_RESULT EQUAL 0)
        message(FATAL_ERROR "Failed to copy vrte_cfg/gen: ${COPY_ERROR}")
    endif()
endif()