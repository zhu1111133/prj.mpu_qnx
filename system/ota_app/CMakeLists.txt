message(STATUS "########################################################################")
message(STATUS "#          This project for ota                                 # ")
message(STATUS "########################################################################")

################################################################################
## CMake minimum version
################################################################################
cmake_minimum_required(VERSION 3.13)

################################################################################
## Setup CMake behaviour
################################################################################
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

set(TARGET_PLATFORMS_OS "qnx_aarch64")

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
endif(ENABLE_QNX)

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
message(STATUS ENABLE_BUILD_APP=${ENABLE_BUILD_APP})

add_subdirectory(src/app/)
add_subdirectory(src/utils/)

if (ENABLE_3RDPARTY_POCO)
    message(STATUS ENABLE_3RDPARTY_POCO=${ENABLE_3RDPARTY_POCO})
    add_subdirectory(3rdparty/poco-1.12.4/)
endif (ENABLE_3RDPARTY_POCO)

