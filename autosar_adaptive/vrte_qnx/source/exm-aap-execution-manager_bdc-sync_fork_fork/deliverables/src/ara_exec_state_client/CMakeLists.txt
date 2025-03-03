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

# ##################################### Shared library #####################################
add_library(ara_exec_state_client_shared SHARED src/FcInit.cpp
    src/CallbackStateClient.cpp
    src/FuncGroupChecker.cpp
    src/StateClientR2111.cpp
    src/VersionInfo_LibrbStateClient.cpp
    src/FunctionGroupState.cpp
    src/FunctionGroup.cpp
    src/StateClientNotificator.cpp
    src/ErrorConversionR2111.cpp
    src/StateClientImpl.cpp)

add_library(EXM::ARA_EXEC_STATE_CLIENT_SHARED ALIAS ara_exec_state_client_shared)

set_target_properties(ara_exec_state_client_shared PROPERTIES OUTPUT_NAME "rb-ara-exec-state-client")

target_link_libraries(ara_exec_state_client_shared EXM::UTILS EXM::THCLT EXM::CFGLDR EXM::STATE_CLIENT_SHARED vrte::pipc_sa)

target_include_directories(ara_exec_state_client_shared BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/ara_exec_state_client/inc
    ${EM_APPL}/deliverables/inc
    ${EM_APPL}/deliverables/inc/${AR_VERSION}
    $<BUILD_INTERFACE:${ARA_CORE_INCLUDE_DIR}>
    ${EM_APPL}/deliverables/src/utils/inc
    ${EM_APPL}/deliverables/src/manifest_front_end/inc
    ${EM_APPL}/deliverables/src/config_loader/inc
    ${EM_APPL}/deliverables/src/function_group_client/inc
    ${EM_APPL}/deliverables/src/log/inc
    ${EM_APPL}/deliverables/src/execution_manager_base/inc
    ${EM_APPL}/deliverables/src/prd_base/inc
    ${EM_APPL}/deliverables/src/ldr/inc
    ${EM_APPL}/deliverables/src/app_launcher/inc
    ${EM_APPL}/deliverables/src/process_state_notifier/inc
)

# ##########################################################################################
# ##################################### Installation #######################################
install(FILES inc/ara_exec_state_client/MemoryPool.hpp DESTINATION include/ara_exec_state_client/)

install(TARGETS ara_exec_state_client_shared DESTINATION lib COMPONENT exm_state_client PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
