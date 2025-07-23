# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

add_library(fgm
        src/FuncGroupManager.cpp
        src/FuncGroup.cpp
        src/FuncGroupContainer.cpp
        src/FuncGroupSocket.cpp
        src/AppInstanceController.cpp
        ${EM_APPL}/deliverables/src/ara_exec_state_client/src/CallbackStateClient.cpp
        ${EM_APPL}/deliverables/src/ara_exec_state_client/src/StateClientR2111.cpp)

add_library(EXM::FGM ALIAS fgm)

target_link_libraries(fgm EXM::UTILS EXM::APW EXM::REP EXM::FGA EXM::MFE ara_exec_state_client_shared vrte::pipc_sa)

target_include_directories(fgm BEFORE PRIVATE
        ${EM_APPL}/deliverables/src/function_group_manager/inc/
        ${EM_APPL}/deliverables/inc/${AR_VERSION}
        ${EM_APPL}/deliverables/src/app_worker/inc
        ${EM_APPL}/deliverables/src/function_group_accessor/inc
        ${EM_APPL}/deliverables/src/utils/inc
        ${EM_APPL}/deliverables/src/../inc
        ${EM_APPL}/deliverables/src/rep/inc
        ${EM_APPL}/deliverables/src/app_launcher/inc
        ${EM_APPL}/deliverables/src/../inc/
        ${EM_APPL}/deliverables/src/ara_exec_state_client/inc
        ${EM_APPL}/deliverables/src/process_state_notifier/inc
)
