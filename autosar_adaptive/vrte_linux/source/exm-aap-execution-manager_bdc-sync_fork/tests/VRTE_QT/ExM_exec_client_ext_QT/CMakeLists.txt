#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_qualification_test_base()

set(EXM_ARA_EXEC_LIB           "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec.so")
message(STATUS "EXM_ARA_EXEC_LIB =         ${EXM_ARA_EXEC_LIB}")

# Create executable for test application - Process A
setup_qt_application(
  TARGET process_test_app_A
  SOURCES process_test_app_A.cpp
  LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC
  INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for test application - Process B
setup_qt_application(
  TARGET process_test_app_B
  SOURCES process_test_app_B.cpp
  LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC
  INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)


# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (process_test_app_A rt pthread)
  target_link_libraries (process_test_app_B rt pthread)
endif ()

# install the test application
install (FILES ${EXM_ARA_EXEC_LIB}       DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
