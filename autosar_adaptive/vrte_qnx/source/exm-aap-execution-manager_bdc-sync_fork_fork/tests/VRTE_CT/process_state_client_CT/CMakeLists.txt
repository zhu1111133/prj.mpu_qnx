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

set(APP_NAME "PDBC_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  main.cpp
  PDBC_CT.cpp
  ${EM_APPL}/deliverables/src/process_state_client/src/ProcessDataBaseClient.cpp

  INCLUDES
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  inc/
  ${PROJECT_SOURCE_DIR}/tests/common/

  LINKS

  EXM::PSC
  EXM::UTILS
  vrte::pipc_sa

  # EXM::TEST_COMMON
  # EXM::TEST_FCT_REPLACEMENT
  test_support
)

set(APP_NAME "PSC_CT")

exm_ct(NAME ${APP_NAME}
  SRC_FILES
  main.cpp
  PSC_CT.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/src/Psc_FcInit.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/src/ProcessDataBaseClient.cpp
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/src/ProcessStateClient.cpp

  INCLUDES
  inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/process_state_notifier/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_accessor/inc/
  ${PROJECT_SOURCE_DIR}/tests/common/

  LINKS
  EXM::LOG
  EXM::PSC
  EXM::UTILS
  EXM::TEST_COMMON
  EXM::TEST_SUPPORT
  vrte::pipc_sa
)