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

if((${AR_VERSION} STREQUAL "R1911") OR (${AR_VERSION} STREQUAL "R2011") OR (${AR_VERSION} STREQUAL "R2111"))
    set(EXM_ARA_EXEC_STATECLIENT "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec-state-client.so")
    message(STATUS "EXM_ARA_EXEC_STATECLIENT =   ${EXM_ARA_EXEC_STATECLIENT}")
endif()

set(EXM_VRTE_STATECLIENT "${CMAKE_SOURCE_DIR}/_bin/lib/librb-state-client.so")
message(STATUS "EXM_VRTE_STATECLIENT =   ${EXM_VRTE_STATECLIENT}")


# Create executable for func_group_tests application
setup_qt_application(
    TARGET ExM_fg_transition_QT
    SOURCES main.cpp App_StateManager.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::STATE_CLIENT_SHARED ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)
                
# Create executable for application A
setup_qt_application(
    TARGET App_A
    SOURCES App_A.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for application B
setup_qt_application(
    TARGET App_B
    SOURCES App_B.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for application C
setup_qt_application(
    TARGET App_C
    SOURCES App_C.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for application D
setup_qt_application(
    TARGET App_D
    SOURCES App_D.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)


# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (ExM_fg_transition_QT rt pthread)
  target_link_libraries (App_A rt pthread)
  target_link_libraries (App_B rt pthread)
  target_link_libraries (App_C rt pthread)
  target_link_libraries (App_D rt pthread)
endif ()

install (FILES     ${EXM_ARA_EXEC_LIB}     DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
if((${AR_VERSION} STREQUAL "R1911") OR (${AR_VERSION} STREQUAL "R2011") OR (${AR_VERSION} STREQUAL "R2111"))
    install (FILES   ${EXM_ARA_EXEC_STATECLIENT}               DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
endif()
install (FILES   ${EXM_VRTE_STATECLIENT}                   DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
