# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
project(ADCC)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})
set(UT_DIR unitest)

### filter the vrte prebuild headers and libs
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/prebuild/* --cs-exclude-file-abs-wildcard=/vrte/*")

### the goooltest_baremetal mandatorily
set(GTEST ../common/googletest_baremetal)
include_directories("${GTEST}/gtest/googletest/include/" "${GTEST}/ext/include/" "${GTEST}/gtest/CppFreeMock" "${GTEST}//gtest/googlemock/include/")
link_directories("build/_build_linux_x86_/googletest_baremetal/")

### add the submodules
add_subdirectory(../common/googletest_baremetal googletest_baremetal)
#add_subdirectory(../common/coco_gtb_demo coco_gtb_demo)
add_subdirectory(../../system/diag/platform/MDiag/gtest/ MDiag)
add_subdirectory(../../system/security/platform/Security_Manager/ut/ security)
add_subdirectory(../../system/inc/protocol/ut inc)
add_subdirectory(../../system/prd/gtest/app_monitor prd)
add_subdirectory(../../system/variant-service/ut variant-service)
add_subdirectory(../../system/logServer/tests logServer)
add_subdirectory(../../system/timesync/tests timeSync)
add_subdirectory(../../system/hw_monitor/utest hwmonitor)
add_subdirectory(../../system/rtsp/gtest rtsp)

