# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
project(MidTrim)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})
set(UT_DIR unitest)

### filter the vrte prebuild headers and libs 
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/prebuild/* --cs-exclude-file-abs-wildcard=*/vrte/*")

### the goooltest_baremetal mandatorily
set(GTEST googletest_baremetal)
include_directories("${GTEST}/gtest/googletest/include/" "${GTEST}/ext/include/")
link_directories("build/_build_qnx_aarch64_/googletest_baremetal/")

set(CMAKE_CXX_FLAGS "-lang-c++ -fno-common -O1 -fno-aggressive-loop-optimizations -g -std=c++14 -D_GLIBCXX_USE_C99=1 -D_QNX_SOURCE -Wall -Wextra -Wconversion -Wuninitialized -Wstrict-aliasing -Wcast-align -Wundef")

### add the submodules
add_subdirectory(googletest_baremetal)
#add_subdirectory(coco_gtb_demo)
#add_subdirectory(../../../einc/gtest einc)
add_subdirectory(../../system/prd/gtest/app_monitor prd)
add_subdirectory(../../system/variant-service/ut variant-service)
add_subdirectory(../../system/logServer/tests logServer)
add_subdirectory(../../system/timesync/tests timeSync)

