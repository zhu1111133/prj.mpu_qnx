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

# Create executable for application App_ChangeToRunningError
setup_qt_application(
    TARGET App_ChangeToRunningError
    SOURCES App_ChangeToRunningError.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::REP EXM::UTILS
)

# Create executable for application App_ChangeToTerminatingError
setup_qt_application(
    TARGET App_ChangeToTerminatingError
    SOURCES App_ChangeToTerminatingError.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::REP EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for application App_EnterTimeout
setup_qt_application(
    TARGET App_EnterTimeout
    SOURCES App_EnterTimeout.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::REP EXM::UTILS
)

# Create executable for application App_ExitTimeout
setup_qt_application(
    TARGET App_ExitTimeout
    SOURCES App_ExitTimeout.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::REP EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)
               
# Create executable for application App_UnexpectedTermination
setup_qt_application(
    TARGET App_UnexpectedTermination
    SOURCES App_UnexpectedTermination.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::REP EXM::UTILS
)

# Create executable for application App_Completion
setup_qt_application(
    TARGET App_Completion
    SOURCES App_Completion.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::REP EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for application App_StateManager
setup_qt_application(
    TARGET App_StateManager
    SOURCES main.cpp App_StateManager.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::REP EXM::UTILS EXM::LOG EXM::STATE_CLIENT_SHARED ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)


install (FILES     ${EXM_ARA_EXEC_LIB}     DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
if((${AR_VERSION} STREQUAL "R1911") OR (${AR_VERSION} STREQUAL "R2011") OR (${AR_VERSION} STREQUAL "R2111"))
    install (FILES   ${EXM_ARA_EXEC_STATECLIENT}               DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
endif()
install (FILES   ${EXM_VRTE_STATECLIENT}                   DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
