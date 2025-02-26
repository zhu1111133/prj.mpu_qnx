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

set(APP_NAME "ExecutionClientExt_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  ExecutionClientExtImpl_CT.cpp
  ${CMAKE_SOURCE_DIR}/deliverables/src/prd_base/src/StateReporter.cpp

  INCLUDES
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc
  ${PROJECT_SOURCE_DIR}/deliverables/inc/R2111/ara/exec/
  ${PROJECT_SOURCE_DIR}/deliverables/src/exclt/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/fds/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/

  LINKS
  EXM::APL
  EXM::ARA_EXEC_SHARED
  EXM::EXCLT
  EXM::PRD_BASE
  EXM::FDS
  EXM::TEST_COMMON
  EXM::TEST_FCT_REPLACEMENT
  test_support
)

set(APP_NAME "ExecutionClient_CT")
exm_ct(NAME ${APP_NAME}
  SRC_FILES
  IExecutionClient_CT.cpp
  ${CMAKE_SOURCE_DIR}/deliverables/src/prd_base/src/StateReporter.cpp

  INCLUDES
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc
  ${PROJECT_SOURCE_DIR}/deliverables/inc/R2111/ara/exec/
  ${PROJECT_SOURCE_DIR}/deliverables/src/exclt/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/fds/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/prd_base/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/

  LINKS
  EXM::APL
  EXM::ARA_EXEC_SHARED
  EXM::EXCLT
  EXM::PRD_BASE
  EXM::FDS
  EXM::TEST_COMMON
  EXM::TEST_FCT_REPLACEMENT
  test_support
)
