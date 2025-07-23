#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

add_library(timers OBJECT
    Timers_OsClock.cpp
    TimeConversion.cpp
    CycleTimer.cpp
    CycleTimeValidator.cpp
)

target_include_directories(timers 
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}
)
