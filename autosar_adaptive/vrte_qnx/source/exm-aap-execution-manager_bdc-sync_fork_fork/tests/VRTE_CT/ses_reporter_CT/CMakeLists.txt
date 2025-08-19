#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2024 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
message(STATUS "Configure ${APP_NAME} in ${CMAKE_BUILD_TYPE}")

set(APP_NAME "SesReporter_CT")

exm_ct(NAME ${APP_NAME}
  SRC_FILES
  main.cpp
  SES_REPORTER_CT.cpp

  INCLUDES
  ${PROJECT_SOURCE_DIR}/deliverables/src/app_launcher/inc
  ${PROJECT_SOURCE_DIR}/deliverables/src/utils/inc/
  ${PROJECT_SOURCE_DIR}/deliverables/src/ses_reporter/inc
  ${PROJECT_SOURCE_DIR}/_gen

  LINKS
  EXM::APL
  EXM::SES_REPORTER
  EXM::TEST_COMMON
  EXM::TEST_SUPPORT
)
