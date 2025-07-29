#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# \copyright (c) 2021-2023, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_library(timers OBJECT
    Timers_OsClock.cpp
    TimeConversion.cpp
    CycleTimer.cpp
    CycleTimeValidator.cpp
)

target_include_directories(timers 
    PUBLIC
        ${PROJECT_SOURCE_DIR}/source 
        ${CMAKE_CURRENT_SOURCE_DIR}
)
