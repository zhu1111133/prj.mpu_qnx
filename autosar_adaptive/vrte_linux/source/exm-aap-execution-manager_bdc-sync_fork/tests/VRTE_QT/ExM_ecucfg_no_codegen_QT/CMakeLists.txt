#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
if (${CONFIG_TYPE} STREQUAL "ECUCFG" AND NOT(${AR_VERSION} STREQUAL "R1810" ))

    setup_qualification_test_base()

    get_filename_component(THIS_TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
    set(EXM_CONFIG_LIB_NAME "ExMConfig-${THIS_TEST_NAME}")
    set(EXM_ARA_EXEC_LIBS     "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec.so")
    set(EXM_STATE_CLIENT_LIBS "${CMAKE_SOURCE_DIR}/_bin/lib/librb-state-client.so")
 
    # Create executable for sm_ecucfg_int_test_wo_codegen application
    setup_qt_application(
        TARGET sm_ecucfg_int_test_wo_codegen
        SOURCES src/sm.cpp
        LIBRARIES EXM::ARA_EXEC EXM::STATE_CLIENT ${GTEST_LIBS}
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    # Create executable for CruiseControlExecWoCodeGen application
    setup_qt_application(
        TARGET CruiseControlExecWoCodeGen
        SOURCES src/cc.cpp
        LIBRARIES EXM::ARA_EXEC_SHARED ${GTEST_LIBS}
    )

    # Create executable for OneShotExecWoCodeGen application
    setup_qt_application(
        TARGET OneShotExecWoCodeGen
        SOURCES src/os.cpp
        LIBRARIES EXM::ARA_EXEC ${GTEST_LIBS}
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    # Create executable for OneShotNonReportingExecWoCodeGen application
    setup_qt_application(
        TARGET OneShotNonReportingExecWoCodeGen
        SOURCES src/osNonReporting.cpp
        LIBRARIES EXM::ARA_EXEC ${GTEST_LIBS}
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    # Link rt and pthread libraries if the build environment is NOT QNX
    if (NOT ${TARGET} STREQUAL "QNX")
    target_link_libraries (sm_ecucfg_int_test_wo_codegen rt pthread)
    target_link_libraries (CruiseControlExecWoCodeGen rt pthread)
    target_link_libraries (OneShotExecWoCodeGen rt pthread)
    target_link_libraries (OneShotNonReportingExecWoCodeGen rt pthread)
    endif ()

    ###############################################################################################
    # install
    install (TARGETS   ${EXM_CONFIG_LIB_NAME}                    DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
    install (FILES     ${EXM_ARA_EXEC_LIBS}                      DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
    install (FILES     ${EXM_STATE_CLIENT_LIBS}                  DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
    install (FILES     ${ECUCFG_LIB_LIBRARIES} DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})

endif()
