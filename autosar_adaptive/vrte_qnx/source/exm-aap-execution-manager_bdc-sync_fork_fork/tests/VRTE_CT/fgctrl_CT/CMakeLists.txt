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

set(APP_NAME "FGCTRL_FGClient_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  FGCTRL_FGClient_CT.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupController.cpp # to be able to mock Socket and MappedPtr
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/PipcChannelSTM.cpp # to be able to mock Socket

  INCLUDES
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/fgctrl_CT/pipc_sa_mock/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_accessor/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/machine_state_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/

  LINKS
  EXM::FGCTRL
)

if("${TARGET}" STREQUAL "QNX")
  set(prd_inc "${PROJECT_SOURCE_DIR}/deliverables/src/prd_qnx/inc/")
else()
  set(prd_inc "${PROJECT_SOURCE_DIR}/deliverables/src/prd_linux/inc/")
endif()

if(UCM_TRIGGER)
set(UCM_TRIGGER_SOURCE "${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/src/UcmTriggerReceiver.cpp")
else()
set(UCM_TRIGGER_SOURCE "")
endif()

set(APP_NAME "FGCTRL_FGM_EM_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  FGCTRL_FGM_EM_CT.cpp
  exm_config/src/ErrorHook.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp # to be able to mock FlatBufferParser
  ${UCM_TRIGGER_SOURCE}
  ${CMAKE_SOURCE_DIR}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp

  INCLUDES
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/fgctrl_CT/mocks/
  ${prd_inc}
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_worker/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/machine_state_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc/

  LINKS
  EXM::EM
)
