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

if("${TARGET}" STREQUAL "QNX")
  set(prd_inc "${PROJECT_SOURCE_DIR}/deliverables/src/prd_qnx/inc/")
else()
  set(prd_inc "${PROJECT_SOURCE_DIR}/deliverables/src/prd_linux/inc/")
endif()

set(APP_NAME "FGM_FGCTRL_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  FGM_FGCTRL_CT.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupController.cpp # to be able to mock Socket and MappedPtr
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/src/StartupStateStarter.cpp # to be able to mock MappedPtr
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/PipcChannelSTM.cpp # to be able to mock Socket

  INCLUDES
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/fgm_CT/pipc_sa_mock/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_accessor/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/machine_state_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_worker/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc/
  ${prd_inc}
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/rep/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/fds/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/

  LINKS
  EXM::FGM
  EXM::FGCTRL
)
set(APP_NAME "FGM_EM_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  FGM_EM_CT.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/src/StartupStateStarter.cpp
  INCLUDES
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_worker/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/fds/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc/
  ${prd_inc}
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_accessor/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc/

  LINKS
  EXM::FGM
)
