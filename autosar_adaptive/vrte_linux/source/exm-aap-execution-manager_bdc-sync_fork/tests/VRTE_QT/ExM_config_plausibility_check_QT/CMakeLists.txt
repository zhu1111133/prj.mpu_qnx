#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

#Build only on QNX, test is OS-specific.
if (${TARGET} STREQUAL "QNX")
    init_qt()

    setup_qt_application(
        TARGET instance_test_app
        SOURCES main.cpp
        LIBRARIES EXM::ARA_EXEC
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    setup_qt_application(
        TARGET completion_app
        SOURCES ../../common/completion_dummy.cpp
        LIBRARIES EXM::ARA_EXEC
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    setup_qt_application(
        TARGET multiple_fg_test_app
        SOURCES main.cpp
        LIBRARIES EXM::ARA_EXEC
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    setup_qt_application(
        TARGET unique_name_app_0
        SOURCES main.cpp
        LIBRARIES EXM::ARA_EXEC
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    setup_qt_application(
        TARGET unique_name_app_1
        SOURCES main.cpp
        LIBRARIES EXM::ARA_EXEC
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )
    
    install (FILES ${log-framework-if_LIBRARIES} DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endif ()