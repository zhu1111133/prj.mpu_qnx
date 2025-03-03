#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

#TODO: Uncomment this test once Problem WI 545520 is resolved


    init_qt()

    # Create executable for Process_timeout_QT application
    setup_qt_application(
        TARGET StateManagerSM
        SOURCES main.cpp StateManager.cpp
        LIBRARIES EXM::ARA_EXEC EXM::LOG EXM::UTILS EXM::STATE_CLIENT ${GTEST_LIBS}
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    # Create executable for Process_A application
    setup_qt_application(
        TARGET Process_A
        SOURCES Process_A.cpp
        LIBRARIES EXM::LOG EXM::ARA_EXEC EXM::UTILS
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    # Create executable for Process_B application
    setup_qt_application(
        TARGET Process_B
        SOURCES Process_B.cpp
        LIBRARIES EXM::LOG EXM::ARA_EXEC EXM::UTILS
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    # Create executable for Process_C application
    setup_qt_application(
        TARGET Process_C
        SOURCES Process_C.cpp
        LIBRARIES EXM::LOG EXM::ARA_EXEC EXM::UTILS
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

        
    # Link rt and pthread libraries if the build environment is NOT QNX
    if (NOT ${TARGET} STREQUAL "QNX")
    target_link_libraries (StateManagerSM rt pthread)
    target_link_libraries (Process_A rt pthread)
    target_link_libraries (Process_B rt pthread)
    target_link_libraries (Process_C rt pthread)
    endif ()