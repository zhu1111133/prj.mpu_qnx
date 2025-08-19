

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

add_library(ldr
    src/LoaderDependency.cpp
    src/Instance.cpp
    src/StateMachine.cpp
)

add_library(EXM::LDR ALIAS ldr)

target_link_libraries(ldr
    EXM::UTILS
    EXM::LOG
)

target_include_directories(ldr BEFORE PRIVATE
    ./inc
    ../utils/inc
    ../config_loader/inc
    ../log/inc
    ../../inc
)

if(TARGET exm_state_client)
    install(DIRECTORY inc/ DESTINATION include COMPONENT exm_state_client)
elseif(TARGET exm_execution_client)
    install(DIRECTORY inc/ DESTINATION include COMPONENT exm_execution_client)
endif()