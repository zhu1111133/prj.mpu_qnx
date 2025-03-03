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

set(APP_NAME "MFE_APL_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  MFE_APL_CT.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp # to be able to mock FlatBufferParser
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/ManifestFrontEndPlatform.cpp

  INCLUDES
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mfe_CT/mocks/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_accessor/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc/

  LINKS
  EXM::APL
  EXM::MFE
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

set(APP_NAME "MFE_EM_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  MFE_EM_CT.cpp
  exm_config/src/ErrorHook.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp
  ${UCM_TRIGGER_SOURCE}
  ${CMAKE_SOURCE_DIR}/tests/common/mocks_flatcfg/cfgldr/ar-21-11/GlobalVariablesExmFlatcfgGenerated.cpp

  INCLUDES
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
  EXM::TEST_COMMON
  test_support
)

set(APP_NAME "MFE_FGA_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  MFE_FGA_CT.cpp

  # recompile mock with flatbufferparser source file
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp # to be able to mock FlatBufferParser

  INCLUDES
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mfe_CT/mocks/
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_full/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_linux/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_qnx/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_worker/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/machine_state_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc/

  LINKS
  EXM::MFE
  EXM::EM
  EXM::UTILS
)

set(APP_NAME "MFE_FGC_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  MFE_FGC_CT.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp # to be able to mock FlatBufferParser
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/ManifestFrontEndPlatform.cpp # to be able to mock ConfigGetter
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/src/FuncGroupController.cpp # to be able to mock Socket and MappedPtr
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/src/PipcChannelSTM.cpp # to be able to mock Socket

  INCLUDES
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mfe_CT/mocks/
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mfe_CT/pipc_sa_mock/
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_controller/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_accessor/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/machine_state_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/fds/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc/

  LINKS
  EXM::FGCTRL
  EXM::MFE
)

set(APP_NAME "MFE_CFGLDR_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  MFE_CFGLDR_CT.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/src/FlatCfgUtils.cpp # to be able to mock FlatBufferParser
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/src/ManifestFrontEndPlatform.cpp # to be able to mock ConfigGetter
  ${PROJECT_SOURCE_DIR}/deliverables/src/exm_config_ecucfg/src/Loader.cpp

  INCLUDES
  ${PROJECT_SOURCE_DIR}/tests/VRTE_CT/mfe_CT/mocks/
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/machine_state_manager/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/exm_config_ecucfg/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc/

  LINKS
  EXM::MFE
)