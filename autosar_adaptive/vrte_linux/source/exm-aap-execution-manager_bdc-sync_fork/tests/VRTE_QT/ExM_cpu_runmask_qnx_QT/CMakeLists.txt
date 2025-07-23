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
        TARGET runmask_check_basic
        SOURCES runmask_check_app.cpp
        LIBRARIES EXM::ARA_EXEC EXM::LOG EXM::UTILS ${GTEST_LIBS}
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )

    setup_qt_application(
        TARGET completion_test_app
        SOURCES completion_test_app.cpp
        LIBRARIES EXM::ARA_EXEC
        INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    )
    
endif ()
