#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

    ###############################################################################################
    setup_qualification_test_base()

    ###############################################################################################
    # Generate libs & executables

    set(EXM_ARA_EXEC_EXECCLIENT  "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec.so")
    message(STATUS "EXM_ARA_EXEC_EXECCLIENT =   ${EXM_ARA_EXEC_EXECCLIENT}")

    set(EXM_ARA_EXEC_STATECLIENT "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec-state-client.so")
    message(STATUS "EXM_ARA_EXEC_STATECLIENT =   ${EXM_ARA_EXEC_STATECLIENT}")

    set(EXM_VRTE_STATECLIENT "${CMAKE_SOURCE_DIR}/_bin/lib/librb-state-client.so")
    message(STATUS "EXM_VRTE_STATECLIENT =   ${EXM_VRTE_STATECLIENT}")

# Create executable for application T_STATECLT_ErrorApp
setup_qt_application(
    TARGET T_STATECLT_ErrorApp
    SOURCES T_STATECLT_ErrorApp.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::REP EXM::UTILS
)

# Create executable for application T_STATECLT_WorkingApp
setup_qt_application(
    TARGET T_STATECLT_WorkingApp
    SOURCES T_STATECLT_WorkingApp.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::REP EXM::UTILS
)

# Create executable for application T_STATECLT_StateManager
setup_qt_application(
    TARGET T_STATECLT_StateManager
    SOURCES main.cpp T_STATECLT_StateManager.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED EXM::REP EXM::UTILS EXM::LOG EXM::ARA_EXEC_STATE_CLIENT_SHARED ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/ ${EM_APPL}/deliverables/src/ara_exec_state_client/inc/
)

install (FILES   ${EXM_ARA_EXEC_LIB}     DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
install (FILES   ${EXM_ARA_EXEC_STATECLIENT}               DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
install (FILES   ${EXM_VRTE_STATECLIENT}                   DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
install (FILES   ${EXM_ARA_EXEC_EXECCLIENT}                DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
install (FILES   ${ECUCFG_AAP_ECU_CONFIGURATION_LIBRARIES} DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
#install (FILES   ${ECUCFG_DATA}                          DESTINATION tests/VRTE_QT/${THIS_TEST_NAME}/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-21-11)
