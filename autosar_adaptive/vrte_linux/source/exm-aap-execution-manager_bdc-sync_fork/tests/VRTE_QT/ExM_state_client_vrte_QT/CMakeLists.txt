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

link_directories (${CMAKE_BINARY_DIR})

# Create executable for func_group_tests application
setup_qt_application(
    TARGET state_client_ifs
    SOURCES main.cpp state_client_ifs.cpp
    LIBRARIES EXM::ARA_EXEC EXM::LOG EXM::STATE_CLIENT EXM::UTILS ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)
                
# Create executable for dummy application
setup_qt_application(
    TARGET deamon_reporting
    SOURCES dummy_app.cpp
    LIBRARIES EXM::ARA_EXEC EXM::LOG EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for one shot application
setup_qt_application(
    TARGET state_client_ifs_one_shot_dummy
    SOURCES oneshot.cpp
    LIBRARIES EXM::STATE_CLIENT
)
    
# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (state_client_ifs rt pthread)
  target_link_libraries (deamon_reporting rt pthread)
  target_link_libraries (state_client_ifs_one_shot_dummy rt pthread)
endif ()



