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
set(GTEST ../../../../unittest/common/googletest_baremetal)
include_directories("${GTEST}/gtest/googletest/include/" "${GTEST}/ext/include/" "${GTEST}/gtest/CppFreeMock" "${GTEST}/gtest/googlemock/include/")
link_directories("../../../../unittest/build/_build_linux_x86_/googletest_baremetal/")


### add the submodules
#add_subdirectory(../../../../system/diag/jetour/MDiag/gtest/ MDiag)
add_subdirectory(../../../../system/diag/platform/MDiag/gtest/ MDiag)
add_subdirectory(../../../../system/diag/platform/EvM/gtest/ EvM)
add_subdirectory(../../../../system/lcm/jetour/tests/gtest/ lcm)
add_subdirectory(../../../../system/esm/gtest/ esm)
add_subdirectory(../../../../system/swupdate/tests swupdate)
add_subdirectory(../../../../system/security/platform/Security_Manager/ut/ security)
add_subdirectory(../../../../system/variant-service/ut variant-service)
add_subdirectory(../../../../system/logServer/tests logServer)
add_subdirectory(../../../../system/timesync/tests timeSync)
