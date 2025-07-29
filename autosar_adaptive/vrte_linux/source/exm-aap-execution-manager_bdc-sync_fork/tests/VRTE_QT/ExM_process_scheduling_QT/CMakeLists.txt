#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_qualification_test_base()

# Create executable for test application
setup_qt_application(
    TARGET test_app_FIFO
    SOURCES test_app_FIFO.cpp
    LIBRARIES EXM::ARA_EXEC EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for test application
setup_qt_application(
    TARGET test_app_RR
    SOURCES test_app_RR.cpp
    LIBRARIES EXM::ARA_EXEC EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for test application
setup_qt_application(
    TARGET test_app_OTHER
    SOURCES test_app_OTHER.cpp
    LIBRARIES EXM::ARA_EXEC EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for test application
setup_qt_application(
    TARGET test_app_NONE
    SOURCES test_app_NONE.cpp
    LIBRARIES EXM::ARA_EXEC EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (test_app_FIFO rt pthread)
  target_link_libraries (test_app_RR rt pthread)
  target_link_libraries (test_app_OTHER rt pthread)
  target_link_libraries (test_app_NONE rt pthread)
endif ()
