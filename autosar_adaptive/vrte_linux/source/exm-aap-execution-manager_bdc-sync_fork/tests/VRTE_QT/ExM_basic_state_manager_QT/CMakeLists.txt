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

# Create executable for demo_state_manager_integration application
setup_qt_application(
    TARGET demo_state_manager_integration
    SOURCES demo_state_manager.cpp
    LIBRARIES EXM::LOG EXM::STATE_CLIENT EXM::UTILS EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)
                
# Create executable for dummy application
setup_qt_application(
    TARGET basic_dummy
    SOURCES dummy_app.cpp
    LIBRARIES EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for sub folder application
setup_qt_application(
    TARGET subfolder_app
    SOURCES subfolder_app.cpp
    LIBRARIES EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    SUBFOLDER subfolder
)
                
# Create executable for one shot application
setup_qt_application(
    TARGET basic_oneshot
    SOURCES oneshot.cpp
)
                    
# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (demo_state_manager_integration rt pthread)
  target_link_libraries (basic_dummy rt pthread)
  target_link_libraries (subfolder_app rt pthread)
  target_link_libraries (basic_oneshot rt pthread)
endif ()