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

set(EXM_VRTE_STATECLIENT "${CMAKE_SOURCE_DIR}/_bin/lib/librb-state-client.so")
message(STATUS "EXM_VRTE_STATECLIENT =   ${EXM_VRTE_STATECLIENT}")
message(STATUS "=============>PATH = ${EM_APPL}/deliverables/inc/${AR_VERSION}/")

# Create executable for AppA0
setup_qt_application(
    TARGET exm_AppA1
    SOURCES exm_AppA.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED 
)

# Create executable for AppB0
setup_qt_application(
    TARGET exm_AppBO
    SOURCES exm_AppB.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
)

# Create executable for AppC
setup_qt_application(
    TARGET exm_AppC1
    SOURCES exm_AppC.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
)

# Create executable for SM
setup_qt_application(
    TARGET exm_SM1
    SOURCES exm_SM.cpp
    LIBRARIES EXM::LOG EXM::STATE_CLIENT_SHARED EXM::UTILS EXM::ARA_EXEC_SHARED
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

     
# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (exm_AppA1 rt pthread)
  target_link_libraries (exm_AppBO rt pthread)
  target_link_libraries (exm_AppC1 rt pthread)
  target_link_libraries (exm_SM1 rt pthread)
endif ()

# install all libraries
install (FILES ${EXM_ARA_EXEC_LIB}       DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
install (FILES ${EXM_VRTE_STATECLIENT}   DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
