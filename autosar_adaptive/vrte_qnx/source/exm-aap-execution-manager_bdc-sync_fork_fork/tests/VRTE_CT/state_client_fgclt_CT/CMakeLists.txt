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

set(APP_NAME "STATE_CLIENT_FGCLT_CT")

exm_ct(NAME ${APP_NAME}
  SRC_FILES
  STATE_CLIENT_FGCLT_CT.cpp

  INCLUDES
  ${PROJECT_SOURCE_DIR}/deliverables/inc/R2111
  ${PROJECT_SOURCE_DIR}/deliverables/src/state_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/function_group_client/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ara_exec_state_client/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/log/inc/

  LINKS
  EXM::ARA_EXEC_STATE_CLIENT_SHARED
  EXM::UTILS
  EXM::THCLT
  ${GTEST_LIBS}
  EXM::TEST_COMMON
  EXM::TEST_SUPPORT
  ${core-types_LIBRARIES}
)
