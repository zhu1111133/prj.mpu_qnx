#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# We find the gtest package and directly use the CMake Targets exported by gtest cmake configuration.
find_package(GTest CONFIG REQUIRED)
if(GTest_FOUND)
    message(STATUS "Gtest package found")
else()
    message(FATAL_ERROR "Gtest package not found")
endif()
