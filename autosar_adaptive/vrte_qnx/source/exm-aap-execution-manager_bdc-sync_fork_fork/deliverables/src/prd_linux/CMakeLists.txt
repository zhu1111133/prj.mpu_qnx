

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

add_library(prd_linux
        src/ProcessDriver.cpp
)

add_library(EXM::PRD ALIAS prd_linux)

target_link_libraries(prd_linux
        EXM::PRD_BASE
)

target_include_directories(prd_linux BEFORE PRIVATE
        ${EM_APPL}/deliverables/src/prd_linux/inc
        ${EM_APPL}/deliverables/src/utils/inc
        ${EM_APPL}/deliverables/src/log/inc
        ${EM_APPL}/deliverables/src/prd_base/inc
        ${EM_APPL}/deliverables/src/fds/inc
        ${EM_APPL}/deliverables/src/app_launcher/inc
        ${EM_APPL}/deliverables/src/rep/inc
        ${EM_APPL}/deliverables/src/process_state_notifier/inc
)
