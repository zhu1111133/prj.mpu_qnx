# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************

cmake_minimum_required(VERSION 3.12)
project(WAVE3)
set(PROJ_ROOT ${CMAKE_CURRENT_LIST_DIR})
set(UT_DIR unitest)
set(GTEST googletest_baremetal)
include_directories("${GTEST}/gtest/googletest/include/" "${GTEST}/ext/include/")
link_directories("../../build/_build_qnx_aarch64_/googletest_baremetal/")

# set(CMAKE_CXX_FLAGS "-lang-c++ -fno-common -O1 -fno-aggressive-loop-optimizations -g -std=c++14 -D_GLIBCXX_USE_C99=1 -D_QNX_SOURCE -Wall -Wextra -Wconversion -Wuninitialized -Wstrict-aliasing -Wcast-align -Wundef")

set(CMAKE_CXX_FLAGS "-fno-common -O1 -fno-aggressive-loop-optimizations -g -std=c++14 -D_GLIBCXX_USE_C99=1 -D_QNX_SOURCE -Wall -Wextra -Wconversion -Wuninitialized -Wstrict-aliasing -Wcast-align -Wundef")

add_subdirectory(googletest_baremetal)
add_subdirectory(../../../ut Security_UT)
