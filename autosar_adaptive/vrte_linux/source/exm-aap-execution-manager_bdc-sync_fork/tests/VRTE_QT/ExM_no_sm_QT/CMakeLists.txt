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
    TARGET no_sm_dummy
    SOURCES dummy_app.cpp
    LIBRARIES EXM::ARA_EXEC EXM::UTILS 
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for one shot application
setup_qt_application(
    TARGET no_sm_oneshot
    SOURCES oneshot.cpp
)

# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (no_sm_dummy rt pthread)
  target_link_libraries (no_sm_oneshot rt pthread)
endif ()
