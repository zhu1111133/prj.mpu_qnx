#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Find threads lib.
set(CMAKE_THREAD_PREFER_PTHREAD TRUE)
set(THREADS_PREFER_PTHREAD_FLAG TRUE)
find_package(Threads REQUIRED)
if(NOT Threads_FOUND)
    message(FATAL_ERROR "External library \"Threads\" not found")
endif()

# google test libs are provided for Linux as well as QNX
find_package(GTest CONFIG REQUIRED)
if(NOT GTest_FOUND)
    message(FATAL_ERROR "Gtest not found")
endif()
add_library(googletest INTERFACE)
target_link_libraries(googletest INTERFACE
    GTest::gmock
    GTest::gtest
    $<$<PLATFORM_ID:Linux>:rt>
    $<$<PLATFORM_ID:Linux>:dl>)
