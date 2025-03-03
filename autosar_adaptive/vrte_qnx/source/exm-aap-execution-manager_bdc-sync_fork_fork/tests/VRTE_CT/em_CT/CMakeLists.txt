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
message(STATUS "Configure ${APP_NAME} in ${CMAKE_BUILD_TYPE}")

if(UCM_TRIGGER)
set(UCM_TRIGGER_SOURCE "${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/src/UcmTriggerReceiver.cpp")
set(UCM_IPC_LIB "UCMS::ucms-ipc")
else()
set(UCM_TRIGGER_SOURCE "")
set(UCM_IPC_LIB "")
endif()

if("${TARGET}" STREQUAL "QNX")

set(APP_NAME "ExecutionManager_QNX_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  ExecutionManager_QNX_CT.cpp
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/common/exm_config/src/ErrorHook.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/utils/TimeoutServer.hpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp # to be able to mock FlatBufferParser
  ${CMAKE_SOURCE_DIR}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/main/src/Trace.cpp # required for QNX build
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/src/ExecutionManagerFull.cpp
  ${UCM_TRIGGER_SOURCE}
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupRequest.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupRequestContainer.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupController.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/src/ExecutionManagerBase.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupManager.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroup.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupContainer.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/src/FuncGroupSocket.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/machine_state_manager/src/MachineStateManager.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/src/AppInstanceController.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/exm_config_ecucfg/src/Loader.cpp
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/Database.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/ManifestFrontEndPlatform.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/Database.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/InstancePriv.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/FuncGroupDefinition.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/FuncGroupStateDefinition.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/FuncGroupData.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/ResourceGroupData.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/LoaderRegistrar.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/DependencyVerifier.cpp
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/ConfigLoader.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/ConfigGetter.cpp
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_worker/src/ApplicationWorker.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_worker/src/ApplicationWorkerRequest.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/src/Notifiers.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/src/Operation.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/src/ApplicationInstance.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/src/ApplicationLauncher.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/src/Timeout.cpp
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/src/Instance.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/src/StateMachine.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/src/LoaderDependency.cpp
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/src/ProcessDriverBase.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/src/ExecInfo.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/src/StateReporter.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/src/StateNotification.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_qnx/src/ProcessDriver.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_qnx/src/ResourceGroupMgmt.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_qnx/src/ProcessLimitDriver.cpp
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/exclt/src/ExecutionClientImpl.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/exclt/src/ExecutionClientExt.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/exclt/src/ExecutionClientExtImpl.cpp
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/fds/src/FileDescriptorServer.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/fds/src/ProcessFdInfo.cpp
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/src/ProcessDataBaseProvider.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/src/ProcessStateNotifier.cpp
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/rep/src/Reporter.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/src/SesReporter.cpp
  #
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/common/exm_config/src/ExMConfig.cpp
  # from exm::utils
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/Channel.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/Mutex.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/Time.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/IpcClient.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/IpcServer.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/IpcChannel.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/PipcChannel.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/PipcChannelSTM.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/ProcessLimits.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/ResourceGroup.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/Thread.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/Timeout.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/DaemonMemoryPool.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/NoisyResource.cpp
  #

  ${PROJECT_SOURCE_DIR}/deliverables/src/log/src/Log.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/log_aralog/src/AraLog.cpp

  INCLUDES
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/em_CT/mocks/
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/em_CT/mocks/qnx/
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/common/exm_config
  ${PROJECT_SOURCE_DIR}/deliverables/src/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_qnx/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_worker/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/machine_state_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/exm_config_ecucfg/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/exm_config_manual/inc/
  ${PROJECT_SOURCE_DIR}/tests/common/mocks_flatcfg/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/fds/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc/
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/exclt/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/rep/inc
  #
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_accessor/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/inc/

  LINKS
  ${UCM_IPC_LIB}
  ${log-framework-if_LIBRARIES}
)

else() # Linux_CT

set(APP_NAME "ExecutionManager_Linux_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  ExecutionManager_Linux_CT.cpp
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/common/exm_config/src/ErrorHook.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp # to be able to mock FlatBufferParser
  ${CMAKE_SOURCE_DIR}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp

  INCLUDES
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/em_CT/mocks/
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/common/exm_config
  ${PROJECT_SOURCE_DIR}/deliverables/src/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_linux/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_worker/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/machine_state_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/

  LINKS
  EXM::EM
  EXM::DUMMY_CONFIG
  EXM::LOG_ARALOG
)

endif()
