

#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_library(fgclt
    src/FuncGroupClient.cpp
    src/FuncGroupJob.cpp
    src/FuncGroupClientRequestHandler.cpp
    src/FuncGroupClientResponseHandler.cpp)

add_library(EXM::FGCLT ALIAS fgclt)

# Make it position independent, because it is used in shared libraries.
set_target_properties(fgclt PROPERTIES POSITION_INDEPENDENT_CODE True)

target_link_libraries(fgclt EXM::UTILS ${core-types_LIBRARIES})

target_include_directories(fgclt BEFORE PRIVATE
    ./inc/
    ../../inc
    ../utils/inc
    ../ses_reporter/inc
)