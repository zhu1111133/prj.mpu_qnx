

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

if(UCM_TRIGGER)
   set(UCM_TRIGGER_CPP src/UcmTriggerReceiver.cpp)
endif()

add_library(em
   src/ExecutionManagerFull.cpp
   src/StartupStateStarter.cpp
   ${UCM_TRIGGER_CPP}
   src/VersionInfo_RbExmd.cpp)

add_library(EXM::EM ALIAS em)

target_link_libraries(em
   EXM::EM_BASE
   EXM::UTILS
   EXM::MFE
   EXM::CONFIGURATION
   EXM::FGM
   EXM::FGCTRL
   EXM::FGCLT
   EXM::FGA
)

if(UCM_TRIGGER)
   target_link_libraries(em UCMS::ucms-ipc)
else()
   # UCM TRIGGER for reloading EXM configuration will not be used.
endif()

target_include_directories(em BEFORE PRIVATE
   ${EM_APPL}/deliverables/src/execution_manager_full/inc/
   ${EM_APPL}/deliverables/src/function_group_manager/inc
   ${EM_APPL}/deliverables/src/execution_manager_base/inc
   ${EM_APPL}/deliverables/src/function_group_controller/inc
   ${EM_APPL}/deliverables/src/machine_state_manager/inc
   ${EM_APPL}/deliverables/src/utils/inc
   ${EM_APPL}/deliverables/src/rep/inc
   ${EM_APPL}/deliverables/src/manifest_front_end/inc
   ${EM_APPL}/deliverables/src/app_launcher/inc
   ${EM_APPL}/deliverables/src/app_worker/inc
   ${EM_APPL}/deliverables/inc/${AR_VERSION}
   ${EM_APPL}/deliverables/src/ara_exec_state_client/inc
   ${EM_APPL}/deliverables/src/ses_reporter/inc
)

if("${TARGET}" STREQUAL "QNX")
   target_include_directories(em BEFORE PRIVATE
   ${EM_APPL}/deliverables/src/prd_qnx/inc
   )
else()
   target_include_directories(em BEFORE PRIVATE
   ${EM_APPL}/deliverables/src/prd_linux/inc
   )
endif()