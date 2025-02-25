## ============================================================================
## Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
##
## The reproduction, distribution and utilization of this document as well as
## the communication of its contents to others without explicit authorization
## is prohibited. Offenders will be held liable for the payment of damages.
##
## All rights reserved in the event of the grant of a patent,
## utility model or design.
## ============================================================================

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/vrte/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/tests/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/arxml/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/carota_app/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/FlashAdapter/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/Recovery_Linux/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/Ucm/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/Ucmm/Common/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/Ucmm/Components/inc/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/Ucmm/Components/VpkgFunctionManager/inc/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Common/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Executable/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/gtest/*")

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/DaProvider/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/DiagProvider/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/DiagRequester/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/DiagSlaveRequester/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/McuInfoRequester/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/SecurityRequester/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/StmRequester/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/UcmmRequester/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/VariantRequester/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/VdaRequester/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/VehicleDataRequester/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/VsmRequester/*")

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/FunctionManager/inc/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/FunctionManager/src/pkgInfoTar.cpp")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/FunctionManager/src/pkgmgr.cpp")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/FunctionManager/src/statemachine.cpp")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/FunctionManager/src/campaignphasevp.cpp")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/FunctionManager/src/funcidle.cpp")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/system/swupdate/src/app/otaclient/Components/FunctionManager/src/funcdownload.cpp")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/3rdparty/*")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*\/utils/*")

set(CMAKE_VERBOSE_MAKEFILE ON)

set(UNIT_TEST true)
set(PROJ_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -g")
SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage -g")

if (DEFINED TARGET_PLATFORMS_OS)
        if (${TARGET_PLATFORMS_OS} STREQUAL "qnx_aarch64")
            set(QNX_AARCH64 TRUE)
            set(QNX TRUE)
            set(BUILD_IN_PROJECT TRUE)
            add_definitions(-DQNX_AARCH64)
            set(AUTOSAR ON)
            add_definitions(-DAUTOSAR)

            include("${PROJECT_SOURCE_DIR}/cmake/qnx_aarch64_vrte.cmake")
        elseif (${TARGET_PLATFORMS_OS} STREQUAL "linux_x86_64")
            message(STATUS "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX")
            set(LINUX_X86_64 TRUE)
            set(BUILD_IN_PROJECT TRUE)
            set(ENABLE_3RDPARTY_POCO ON)
            add_definitions(-DLINUX_X86_64)
            set(AUTOSAR OFF)
            set(CMAKE_CXX_STANDARD 17)
        endif (${TARGET_PLATFORMS_OS} STREQUAL "qnx_aarch64")

        if (BUILD_IN_PROJECT)
            message(STATUS "########################################################################")
            message(STATUS "#       This project build by swupdate script ${TARGET_PLATFORMS_OS}   # ")
            message(STATUS "########################################################################")
        endif (BUILD_IN_PROJECT)
else (DEFINED TARGET_PLATFORMS_OS)
        set(QNX_AARCH64 TRUE)
        set(QNX TRUE)
        set(BUILD_IN_PROJECT TRUE)
        add_definitions(-DQNX_AARCH64)
        set(AUTOSAR ON)
        add_definitions(-DAUTOSAR)
        set(TARGET_PLATFORMS_OS  "qnx_aarch64")
        message(STATUS "########################################################################")
        message(STATUS "#       This project build by submodule of w3-up1-bsw-vrte  # ")
        message(STATUS "########################################################################")
        set(ARXML_INTERFACE_ROOT_PATH ${PROJ_ROOT}/../com/interfaces/)
        set(ARXML_EXECUTABLE_ROOT_PATH ${PROJ_ROOT}/../vrte/ecu_cfg/w3.3_m_machine/executable/)
        set(ARXML_DEPLOY_ROOT_PATH ${PROJ_ROOT}/../com/deployments/)
endif (DEFINED TARGET_PLATFORMS_OS)

message(STATUS "AUTOSAR: ${AUTOSAR}")
add_definitions(-DUNIT_TEST)
add_definitions(-DUNIT_TEST_BASE_DIR="${CMAKE_INSTALL_PREFIX}/${UT_DIR}/swupdate")

set(GTEST_SWUP_LIB_DIRS ${PROJ_ROOT}/src/utils)
#include(${GTEST_SWUP_LIB_DIRS}/CMakeLists.txt)

include(${PROJ_ROOT}/cmake/GTest-Config.cmake)
include(${PROJ_ROOT}/cmake/Poco-Config.cmake)
# include(${PROJ_ROOT}/cmake/Utility.cmake)

message(STATUS "inc:${POCO_INC_PATH}")
message(STATUS "================================Start load test cases ======================================")

message(STATUS TARGET_PLATFORMS_OS=${TARGET_PLATFORMS_OS})

set(GTEST_TOP_DIR ${PROJ_ROOT}/../vrte/unitest/linux_x86/googletest_baremetal/)
message(STATUS "gtest source include dir: ${GTEST_TOP_DIR}")

set(GMOCK_SRC_DIR ${GTEST_TOP_DIR}/gtest/googlemock/include)
include_directories(${GMOCK_SRC_DIR})
message(STATUS "gmock source include dir: ${GMOCK_SRC_DIR}")

set(MOCK_PATH ${CMAKE_CURRENT_SOURCE_DIR}/SWUP_UT/mocks)
include_directories(${MOCK_PATH})
message(STATUS "gmock swupdate dir: ${MOCK_PATH}")

set(MOCK_SRC_LIST "")
set(MOCK_SUB_DIR_LIST "com" "core" "log" "per")
foreach (SUB_DIR ${MOCK_SUB_DIR_LIST})
    aux_source_directory(${MOCK_PATH}/ara/${SUB_DIR} MOCK_SRC_LIST)
endforeach ()

set(UTILITY_LIB_PATH ${UT_DIR})
# set library search path
link_directories(${UTILITY_LIB_PATH})
message(STATUS "UTILITY_LIB_PATH: ${UTILITY_LIB_PATH}")

# build utility lib
build_utility(${UTILITY_LIB_PATH})

# set(MOCK_SRC_LIST "")
# list(APPEND MOCK_SRC_LIST ${MOCK_PATH}/ara/log/logger.cpp)
# list(APPEND MOCK_SRC_LIST ${MOCK_PATH}/ara/core/abort.cpp)
# list(APPEND MOCK_SRC_LIST ${MOCK_PATH}/ara/per/key_value_storage.cpp)
# list(APPEND MOCK_SRC_LIST ${MOCK_PATH}/ara/per/file_storage.cpp)

add_subdirectory(SWUP_UT/otaclient/Components/)
# add_subdirectory(SWUP_UT/FlashAdapter/Components/)
#add_subdirectory(SWUP_UT/Ucm/Components/)
add_subdirectory(SWUP_UT/Ucmm/Components/)
#add_subdirectory(APP_UT/app/otaclient)
#add_subdirectory(APP_UT/app/vehicle_driver)
#add_subdirectory(APP_UT/app/vehicle_state_manager)
