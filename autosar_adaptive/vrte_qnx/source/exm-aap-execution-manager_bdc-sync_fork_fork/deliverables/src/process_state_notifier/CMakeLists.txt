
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

add_library(psn src/ProcessDataBaseProvider.cpp src/ProcessStateNotifier.cpp)
add_library(EXM::PSN ALIAS psn)
target_link_libraries(psn
    EXM::LOG
    EXM::UTILS
    vrte::pipc_sa)
target_include_directories(psn BEFORE PRIVATE
    ./inc
    ../../inc
    ../process_state_client/inc
    ../app_launcher/inc
    ${CMAKE_SOURCE_DIR}/deliverables/inc/${AR_VERSION}
    ../log/inc
    ../utils/inc
)
