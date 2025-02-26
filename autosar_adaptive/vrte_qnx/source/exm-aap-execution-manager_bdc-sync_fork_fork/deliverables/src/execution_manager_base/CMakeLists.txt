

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

add_library(em_base
   src/ExecutionManagerBase.cpp)

add_library(EXM::EM_BASE ALIAS em_base)

target_link_libraries(em_base
   EXM::UTILS
   EXM::REP
   EXM::MFE
   EXM::FDS
   EXM::PRD
   EXM::LOG
   EXM::APL
   EXM::APW
   EXM::LDR
   EXM::SES_REPORTER
)

target_include_directories(em_base BEFORE PRIVATE
   ${EM_APPL}/deliverables/src/execution_manager_base/inc/
   ${EM_APPL}/deliverables/src/utils/inc
   ${EM_APPL}/deliverables/src/rep/inc
   ${EM_APPL}/deliverables/src/manifest_front_end/inc
   ${EM_APPL}/deliverables/src/app_launcher/inc
   ${EM_APPL}/deliverables/src/app_worker/inc
   ${EM_APPL}/deliverables/src/fds/inc
   ${EM_APPL}/deliverables/src/ldr/inc
   ${EM_APPL}/deliverables/src/prd_base/inc
   ${EM_APPL}/deliverables/src/ses_reporter/inc
)

if("${TARGET}" STREQUAL "QNX")
   target_include_directories(em_base BEFORE PRIVATE
   ${EM_APPL}/deliverables/src/prd_qnx/inc
   )
else()
   target_include_directories(em_base BEFORE PRIVATE
   ${EM_APPL}/deliverables/src/prd_linux/inc
   )
endif()
