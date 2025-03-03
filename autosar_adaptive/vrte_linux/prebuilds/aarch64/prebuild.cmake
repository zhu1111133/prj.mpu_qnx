# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------


#include GTest from QNX SDK
get_filename_component(GTEST_PATH "${CMAKE_CURRENT_LIST_DIR}/lib/cmake/GTest" ABSOLUTE) # get absoulte gtestpath
#list(APPEND CMAKE_MODULE_PATH ${GTEST_PATH}) # including gtest module path to cmake include module path
list(APPEND CMAKE_FIND_ROOT_PATH ${GTEST_PATH}) # including gtest module path to cmakefind module path


