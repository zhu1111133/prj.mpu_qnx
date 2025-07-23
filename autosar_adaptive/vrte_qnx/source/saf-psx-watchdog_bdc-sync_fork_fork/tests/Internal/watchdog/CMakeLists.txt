#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

add_executable(watchdogTestApp
    WatchdogTestApp.c)
    

target_include_directories(watchdogTestApp PUBLIC ${PROJECT_SOURCE_DIR}/source)
target_include_directories(watchdogTestApp PUBLIC ${PROJECT_SOURCE_DIR}/include)

