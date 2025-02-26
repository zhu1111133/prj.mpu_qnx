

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

add_library(prd_qnx
        src/ProcessDriver.cpp
        src/ProcessLimitDriver.cpp
        src/ResourceGroupMgmt.cpp
)

add_library(EXM::PRD ALIAS prd_qnx)

target_link_libraries(prd_qnx
        EXM::PRD_BASE
)

target_include_directories(prd_qnx BEFORE PRIVATE
        ./inc
        ../utils/inc
        ../log/inc
        ../prd_base/inc
        ../fds/inc
        ../app_launcher/inc
        ../rep/inc
        ../process_state_notifier/inc
        ../../inc
)
