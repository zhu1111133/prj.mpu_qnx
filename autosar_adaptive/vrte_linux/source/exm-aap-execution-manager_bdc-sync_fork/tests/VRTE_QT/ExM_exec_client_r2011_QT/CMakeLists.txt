#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
init_qt()

# Create executable for test application
setup_qt_application(
  TARGET AppA_NotReporting
  SOURCES AppA_NotReporting.cpp
  LIBRARIES EXM::ARA_EXEC
  INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for test application
setup_qt_application(
  TARGET r2011_execution_client_test_app
  SOURCES r2011_execution_client_test_app.cpp
  LIBRARIES EXM::ARA_EXEC_SHARED EXM::UTILS
)

setup_qt_application(
  TARGET r2011_exclt_test_app_CWrapper
  SOURCES r2011_exclt_test_app_CWrapper.c
  LIBRARIES EXM::ARA_EXEC_SHARED EXM::UTILS
)

set_source_files_properties(r2011_exclt_test_app_CWrapper.c PROPERTIES LANGUAGE C )


# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (AppA_NotReporting rt pthread)
  target_link_libraries (r2011_execution_client_test_app rt pthread)
  target_link_libraries (r2011_exclt_test_app_CWrapper rt pthread)
endif ()