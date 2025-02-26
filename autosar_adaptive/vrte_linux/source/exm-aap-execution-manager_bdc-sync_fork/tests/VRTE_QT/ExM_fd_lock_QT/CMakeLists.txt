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

# Create executable for dummy application
setup_qt_application(
    TARGET test_App
    SOURCES test_App.cpp
    LIBRARIES EXM::ARA_EXEC ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}
)

# install the test app and the aralog mock library, if required
if(NOT ${LOGGER_TYPE} STREQUAL "ARALOG")
    install (TARGETS mock_librb-aralog DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endif()

