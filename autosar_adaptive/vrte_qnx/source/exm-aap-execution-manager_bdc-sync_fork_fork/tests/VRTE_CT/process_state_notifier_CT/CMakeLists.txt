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

set(APP_NAME "PDBP_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  main.cpp
  PDBP_CT.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/src/ProcessDataBaseProvider.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/src/ProcessStateNotifier.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/inc/UnrecoverableStateAccessor.hpp

  INCLUDES
  inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/tests/common/
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc

  LINKS
  EXM::PSN
  EXM::CFGLDR
  EXM::UTILS
  vrte::pipc_sa
  EXM::TEST_COMMON
  EXM::TEST_FCT_REPLACEMENT
  test_support
)

set(APP_NAME "PSN_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  main.cpp
  PSN_CT.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/src/ProcessDataBaseProvider.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/src/ProcessStateNotifier.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/inc/UnrecoverableStateAccessor.hpp

  INCLUDES
  inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/config_loader/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/tests/common/
  ${PROJECT_SOURCE_DIR}/deliverables/src/manifest_front_end/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/execution_manager_base/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/ldr/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc

  LINKS
  EXM::PSN
  EXM::CFGLDR
  EXM::UTILS
  vrte::pipc_sa
  EXM::TEST_COMMON
  EXM::TEST_FCT_REPLACEMENT
  test_support
)