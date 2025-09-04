# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************


if(MODE STREQUAL "NORMAL")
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
project(swupdate)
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
option(ENABLE_3RDPARTY_POCO "Enable 3rdparty POCO" OFF)
option(ENABLE_3RDPARTY_LDPRELOAD "Enable 3rdparty LDPRELOAD" OFF)
option(ENABLE_ROLLBACK_TEST "Enable rollback test" OFF)
option(ENABLE_SMOON_TEST "Enable smoon test" OFF)
option(ENABLE_RECOVERY "Enable recovery app" OFF)
option(ENABLE_AUTOSAR "Enable AUTOSAR" ON)
option(ENABLE_QNX "Enable QNX" OFF)
option(ENABLE_DOIP "Enable DOIP" OFF)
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
include(${PROJ_ROOT}/cmake/Poco-Config.cmake)
include(${PROJ_ROOT}/cmake/Utility.cmake)
include(${PROJ_ROOT}/cmake/Project-Config.cmake)

set_project_info()
# update TARGET_PLATFORMS_OS
set_target_platforms_os()
# update VRTE_SDK_ROOT/VRTE_TOOL_ROOT/ARXML_INTERFACE_ROOT_PATH/ARXML_EXECUTABLE_ROOT_PATH
set_vrte_path()
# update INSTALL_PATH_ROOT
set_install_path()

set(VRTE_SDK_DIR_NAME "vrte_linux")
set(J6E_SDK_NAME "j6e_sdk")
set(COM_VRTE_DIR_NAME "vrte")
set(CUR_PREBUILD_LIB_DIR ${TARGET_PLATFORMS_OS})
if(DEFINED VRTE_TYPE)
    if(${VRTE_TYPE} STREQUAL "VRTE_QNX")
        set(ENABLE_QNX "ON")
    endif()
endif(DEFINED VRTE_TYPE)

if(ENABLE_QNX)
    set(COM_VRTE_DIR_NAME "vrte_r2408")
    set(VRTE_SDK_DIR_NAME "vrte_qnx")
    set(CUR_PREBUILD_LIB_DIR "qnx_aarch64")
    set(J6E_SDK_NAME "j6b_sdk")
    set(QNX TRUE)
    set(ENABLE_RECOVERY "ON")
    add_definitions(-DQNX_AARCH64)
    # using vrte 2408 for qnx platform
    add_definitions(-DVRTE_VER2408)
else(ENABLE_QNX)
    set(QNX FALSE)
    # using vrte 2306 for linux platform
    add_definitions(-DVRTE_VER2306)
    if (${TARGET_PLATFORMS_OS} STREQUAL "linux_aarch64")
        add_definitions(-DLINUX_AARCH64)
    elseif (${TARGET_PLATFORMS_OS} STREQUAL "linux_x86_64")
        set(LINUX_X86_64 TRUE)
        add_definitions(-DLINUX_X86_64)
        set(ENABLE_HR_LIB OFF)
    endif ()
endif(ENABLE_QNX)

if (ENABLE_BUILD_IN_PROJ)

    set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/${VRTE_SDK_DIR_NAME}/prebuilds/${TARGET_ARCHITECTURE}/sdk/ CACHE STRING "vrte sdk root path")
    set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool/ CACHE STRING "vrte tool path")
    set(ARXML_INTERFACE_ROOT_PATH ${PROJ_ROOT}/src/app/arxml/interfaces/)
    set(ARXML_EXECUTABLE_ROOT_PATH ${PROJ_ROOT}/src/app/arxml/executable/)
    set(ARXML_DEPLOY_ROOT_PATH ${PROJ_ROOT}/src/app/arxml/deployments/)

    set(J6E_SDK_PATH ${PROJ_ROOT}/../../chipcode/${J6E_SDK_NAME})
    set(DRIVE_UPDATE_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/${CUR_PREBUILD_LIB_DIR}/libHBre/)
    set(DRIVE_UPDATE_DEV_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/${CUR_PREBUILD_LIB_DIR}/libHBre/)

    message(STATUS "########################################################################")
    message(STATUS "#       This project build by swupdate script ${TARGET_PLATFORMS_OS}   # ")
    message(STATUS "########################################################################")

else(ENABLE_BUILD_IN_PROJ)

    set(VRTE_SDK_ROOT ${PROJ_ROOT}/../../autosar_adaptive/${VRTE_SDK_DIR_NAME}/prebuilds/${TARGET_ARCHITECTURE}/sdk/ CACHE STRING "vrte sdk root path")
    set(VRTE_TOOL_ROOT ${PROJ_ROOT}/../../autosar_adaptive/vrte_tool/ CACHE STRING "vrte tool path")
    set(ARXML_INTERFACE_ROOT_PATH ${PROJ_ROOT}/../../com/${COM_VRTE_DIR_NAME}/interfaces/)
    set(ARXML_EXECUTABLE_ROOT_PATH ${PROJ_ROOT}/../../customers/ppj_fvg4/vrte_cfg/j6b_single_machine/executable/)
    set(ARXML_DEPLOY_ROOT_PATH ${PROJ_ROOT}/../../customers/ppj_fvg4/vrte_cfg/instances/)

    set(J6E_SDK_PATH ${PROJ_ROOT}/../../chipcode/${J6E_SDK_NAME})
    set(DRIVE_UPDATE_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/${CUR_PREBUILD_LIB_DIR}/libHBre/)
    set(DRIVE_UPDATE_DEV_LIB_DIRS ${PROJ_ROOT}/prebuild/lib/${CUR_PREBUILD_LIB_DIR}/libHBre/)

    message(STATUS "########################################################################")
    message(STATUS "#       This project build by submodule of w3-up1-bsw-vrte  # ")
    message(STATUS "########################################################################")

endif(ENABLE_BUILD_IN_PROJ)

message(STATUS "ENABLE_BUILD_IN_PROJ=${ENABLE_BUILD_IN_PROJ}")
message(STATUS "VRTE_SDK_DIR_NAME=${VRTE_SDK_DIR_NAME}")
message(STATUS "CUR_PREBUILD_LIB_DIR=${CUR_PREBUILD_LIB_DIR}")
message(STATUS "COM_VRTE_DIR_NAME=${COM_VRTE_DIR_NAME}")

#include Horizon-Config.cmake after we set J6E_SDK_PATH
include(${PROJ_ROOT}/cmake/Horizon-Config.cmake)
if(ENABLE_RECOVERY)
    include(${PROJ_ROOT}/cmake/Security-Config.cmake)
endif(ENABLE_RECOVERY)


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

if (ENABLE_ROLLBACK_TEST)
    message(STATUS ENABLE_ROLLBACK_TEST=${ENABLE_ROLLBACK_TEST})
    add_definitions(-DTEST_DEPLOY_FAILED)
    add_definitions(-DTEST_ACTIVATE_FAILED)
    add_definitions(-DTEST_ENABLE_ROLLBACK)
endif (ENABLE_ROLLBACK_TEST)

if (ENABLE_SMOON_TEST)
    message(STATUS ENABLE_SMOON_TEST=${ENABLE_SMOON_TEST})
    add_definitions(-DTEST_NO_MATTER_UPDATE_MODE)
endif (ENABLE_SMOON_TEST)

################################################################################
## Build directories
################################################################################
set(LIBRARY_OUTPUT_PATH ${PROJECT_BINARY_DIR}/lib)
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin/)

################################################################################
## Build directories
################################################################################

if (ENABLE_GTEST)
    SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
    SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
    message(STATUS ENABLE_GTEST=${ENABLE_GTEST})
    add_subdirectory(tests)
    add_definitions(-DGOOGLE_TEST)
endif (ENABLE_GTEST)

message(STATUS ENABLE_BUILD_APP=${ENABLE_BUILD_APP})

#if (ENABLE_BUILD_APP)
    add_subdirectory(src/app/)
#endif (ENABLE_BUILD_APP)

add_subdirectory(src/utils/)

if (ENABLE_3RDPARTY_POCO)
    message(STATUS ENABLE_3RDPARTY_POCO=${ENABLE_3RDPARTY_POCO})
    add_subdirectory(3rdparty/poco-1.12.4/)
endif (ENABLE_3RDPARTY_POCO)

if (ENABLE_3RDPARTY_LDPRELOAD)
    message(STATUS ENABLE_3RDPARTY_LDPRELOAD=${ENABLE_3RDPARTY_LDPRELOAD})
    add_subdirectory(3rdparty/ldpreload_callstack/)
endif (ENABLE_3RDPARTY_LDPRELOAD)

if (ENABLE_BUILD_TEST)
    message(STATUS ENABLE_BUILD_TEST=${ENABLE_BUILD_TEST})
    add_subdirectory(examples)
endif (ENABLE_BUILD_TEST)

message(STATUS "CMAKE_INCLUDE_PATH=${CMAKE_INCLUDE_PATH}")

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

elseif(MODE STREQUAL "UT")



message(STATUS "########################################################################")
message(STATUS "#          This project for swupdate UT                                # ")
message(STATUS "########################################################################")


# 设置最低 CMake 版本
cmake_minimum_required(VERSION 3.10)

# 定义项目名称和版本
project(swupdate VERSION 1.0)

# 设置项目根目录
#set(PROJ_ROOT ${CMAKE_SOURCE_DIR} CACHE PATH "Project root")
get_filename_component(CURRENT_DIR "${CMAKE_CURRENT_LIST_DIR}" ABSOLUTE)
get_filename_component(PROJ_ROOT "${CURRENT_DIR}/../../" ABSOLUTE)

# 可选：规范化路径（去除 ../ 等）
get_filename_component(PROJ_ROOT "${PROJ_ROOT}" REALPATH)

message(STATUS "PROJ_ROOT:${PROJ_ROOT}")

# 查找并包含 GoogleTest
find_package(GTest REQUIRED)

set(CMAKE_PREFIX_PATH 

    "/usr/local/include" 
    "${PROJ_ROOT}/autosar_adaptive/vrte_tool/vrteb/bin/modules/"  
    "${PROJ_ROOT}/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/"  
    "${PROJ_ROOT}/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/include/com/"
    "${PROJ_ROOT}/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/include/"
    "${PROJ_ROOT}/autosar_adaptive/vrte_linux/prebuilds/x86_64/sdk/include/ara/"
    #/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/system/swupdate/3rdparty
    #"${PROJ_ROOT}/system/swupdate/3rdparty/poco-1.12.4/"  
    #/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/system/swupdate/3rdparty/poco-1.12.4/Foundation/include/Poco/MD5Engine.h
    "${PROJ_ROOT}/system/swupdate/3rdparty/poco-1.12.4/Foundation/include/"  
    # 如有其他路径，继续追加
)
message(STATUS "CMAKE_PREFIX_PATH:${CMAKE_PREFIX_PATH}")


#set(MOCK_PATH ${PROJ_ROOT}/SWUP_UT/mocks)
#include_directories(${MOCK_PATH})
#message(STATUS "gmock swupdate dir: ${MOCK_PATH}")

#set(MOCK_SRC_LIST "")
#set(MOCK_SUB_DIR_LIST "com" "core" "log" "per")
#foreach (SUB_DIR ${MOCK_SUB_DIR_LIST})
#    aux_source_directory(${MOCK_PATH}/ara/${SUB_DIR} MOCK_SRC_LIST)
#endforeach ()

option(ENABLE_NO_UPDATE_MODE "Enable no update mode" ON)


#include_directories(${GTEST_INCLUDE_DIRS})



include(${PROJ_ROOT}/system/swupdate/cmake/AutoSar-Config.cmake)
#/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/system/swupdate/cmake/Utility.cmake
include(${PROJ_ROOT}/system/swupdate/cmake/Utility.cmake)
include(${PROJ_ROOT}/system/swupdate/cmake/Poco-Config.cmake)
#/home/xbe3szh/Desktop/test_mpc4/UT_SWupdate/cmake/Horizon-Config.cmake
include(${PROJ_ROOT}/system/swupdate/cmake/Horizon-Config.cmake)
message(STATUS "include End, start add src")

message(STATUS "start add app")
# 添加 src 和 tests 目录
add_subdirectory(${PROJ_ROOT}/system/swupdate/src)
message(STATUS "start add SWUP_UT")
#/home/xbe3szh/Desktop/MPC4_QNX/apu/prj.mpu_qnx/system/swupdate/test_mpc4
add_subdirectory(${PROJ_ROOT}/system/swupdate/test_mpc4)

#add_subdirectory(3rdparty)
endif()


