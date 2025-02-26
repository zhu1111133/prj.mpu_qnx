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


# Create executable for state_manager_integration application
setup_qt_application(
    TARGET ExM_standalone_QT
    SOURCES main.cpp state_manager.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED ${GTEST_LIBS} EXM::LOG EXM::STATE_CLIENT_SHARED EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/ ${EM_APPL}/deliverables/inc/
)
                
# Create executable for basic application
setup_qt_application(
    TARGET basic_application
    SOURCES basic_application.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for sub folder application
setup_qt_application(
    TARGET subfolder_application
    SOURCES subfolder_application.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    SUBFOLDER subfolder
)
                
# Create executable for one shot application
setup_qt_application(
    TARGET oneshot_application
    SOURCES oneshot_application.cpp
)                

# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (ExM_standalone_QT rt pthread)
  target_link_libraries (basic_application rt pthread)
  target_link_libraries (subfolder_application rt pthread)
  target_link_libraries (oneshot_application rt pthread)
endif ()

# install both demo_state_manager_integration and dummy application
install (FILES ${EXM_ARA_EXEC_LIB}       DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
install (FILES ${EXM_VRTE_STATECLIENT}   DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
