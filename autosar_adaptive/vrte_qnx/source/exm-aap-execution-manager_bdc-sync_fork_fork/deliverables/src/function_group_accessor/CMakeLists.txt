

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

add_library(fga INTERFACE)
add_library(EXM::FGA ALIAS fga)
target_link_libraries(fga INTERFACE EXM::UTILS)
target_include_directories(fga INTERFACE
    ./inc
    ../utils/inc
    ../config_loader/inc
    ../process_state_notifier/inc
    ../process_state_client/inc
    ../log/inc
    ../ldr/inc
    ../../inc/${AR_VERSION}
)