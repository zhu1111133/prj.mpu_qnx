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

# Create executable for func_group_tests application
setup_qt_application(
    TARGET func_group_tests
    SOURCES main.cpp fg_state_manager.cpp
    LIBRARIES EXM::ARA_EXEC EXM::STATE_CLIENT ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)
                
# Create executable for dummy application
setup_qt_application(
    TARGET fg_test_app_reporting
    SOURCES dummy_app.cpp
    LIBRARIES EXM::ARA_EXEC EXM::LOG EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for one shot application
setup_qt_application(
    TARGET fg_test_app_not_reporting
    SOURCES oneshot.cpp
)
    
# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (func_group_tests rt pthread)
  target_link_libraries (fg_test_app_reporting rt pthread)
  target_link_libraries (fg_test_app_not_reporting rt pthread)
endif ()