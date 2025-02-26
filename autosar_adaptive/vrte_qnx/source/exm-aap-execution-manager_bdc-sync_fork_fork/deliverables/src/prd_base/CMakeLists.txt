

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

add_library(prd_base
        src/ProcessDriverBase.cpp
        src/ExecInfo.cpp
        src/StateReporter.cpp
        src/StateNotification.cpp
)

add_library(EXM::PRD_BASE ALIAS prd_base)

target_link_libraries(prd_base
        EXM::APL
        EXM::UTILS
        EXM::REP
        EXM::FDS
        EXM::LDR
        EXM::EXCLT
        EXM::CFGLDR
        vrte::pipc_sa
)

target_compile_definitions(prd_base PUBLIC EXM_AR_VERSION_${AR_VERSION}=1)
target_include_directories(prd_base BEFORE PRIVATE
        ${EM_APPL}/deliverables/src/prd_base/inc/
        ${EM_APPL}/deliverables/src/utils/inc
        ${EM_APPL}/deliverables/src/app_launcher/inc
        ${EM_APPL}/deliverables/src/rep/inc
        ${EM_APPL}/deliverables/src/fds/inc
        ${EM_APPL}/deliverables/src/exclt/inc
        ${EM_APPL}/deliverables/src/process_state_notifier/inc
        ${EM_APPL}/deliverables/inc
)
