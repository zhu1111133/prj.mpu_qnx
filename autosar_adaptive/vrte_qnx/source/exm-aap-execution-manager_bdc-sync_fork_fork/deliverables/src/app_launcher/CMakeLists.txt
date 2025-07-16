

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

add_library(apl
        src/Notifiers.cpp
        src/Operation.cpp
        src/ApplicationInstance.cpp
        src/ApplicationLauncher.cpp
        src/Timeout.cpp)

add_library(EXM::APL ALIAS apl)

target_link_libraries(apl
        EXM::UTILS
        EXM::REP
        EXM::PSN
)

target_include_directories(apl BEFORE PRIVATE
        ./inc/
        ../process_state_notifier/inc/
        ../rep/inc
        ../utils/inc
        ../process_state_client/inc
        ../process_state_notifier/inc
        ../ses_reporter/inc
        ../../inc
)
