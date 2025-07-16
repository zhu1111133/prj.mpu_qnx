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

set(EXM_ARA_EXEC_LIB           "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec.so")
message(STATUS "EXM_ARA_EXEC_LIB =         ${EXM_ARA_EXEC_LIB}")

set(EXM_VRTE_STATECLIENT "${CMAKE_SOURCE_DIR}/_bin/lib/librb-state-client.so")
message(STATUS "EXM_VRTE_STATECLIENT =   ${EXM_VRTE_STATECLIENT}")

# Create executable for AppA0
setup_qt_application(
    TARGET exm_AppA0
    SOURCES exm_AppA.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
)

# Create executable for AppB0
setup_qt_application(
    TARGET exm_AppB0
    SOURCES exm_AppB.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
)

# Create executable for AppB1
setup_qt_application(
    TARGET exm_AppB1
    SOURCES exm_AppB.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
)

# Create executable for AppB2
setup_qt_application(
    TARGET exm_AppB2
    SOURCES exm_AppB.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
)

# Create executable for AppB3
setup_qt_application(
    TARGET exm_AppB3
    SOURCES exm_AppB.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
)

# Create executable for AppB4
setup_qt_application(
    TARGET exm_AppB4
    SOURCES exm_AppB.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
)

# Create executable for AppC0
setup_qt_application(
    TARGET exm_AppC0
    SOURCES exm_AppC.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
)

# Create executable for AppD0
setup_qt_application(
    TARGET exm_AppD0
    SOURCES exm_AppD.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC_SHARED
)

# Create executable for SM
setup_qt_application(
    TARGET exm_SM
    SOURCES exm_SM.cpp
    LIBRARIES EXM::LOG EXM::STATE_CLIENT_SHARED EXM::UTILS EXM::ARA_EXEC_SHARED
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)
     
# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (exm_AppA0 rt pthread)
  target_link_libraries (exm_AppB0 rt pthread)
  target_link_libraries (exm_AppB1 rt pthread)
  target_link_libraries (exm_AppB2 rt pthread)
  target_link_libraries (exm_AppB3 rt pthread)
  target_link_libraries (exm_AppB4 rt pthread)
  target_link_libraries (exm_AppC0 rt pthread)
  target_link_libraries (exm_AppD0 rt pthread)
  target_link_libraries (exm_SM rt pthread)
endif ()

# install all apps
install (FILES ${EXM_ARA_EXEC_LIB}       DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
install (FILES ${EXM_VRTE_STATECLIENT}   DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
