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

# Create executable for UID_GID
setup_qt_application(
    TARGET UID_GID
    SOURCES UID_GID.cpp
    LIBRARIES EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for UID_GID_BY_NAME
# Need a second executable to satisfy the sanity checks in do_tests.sh
setup_qt_application(
    TARGET UID_GID_BY_NAME
    SOURCES UID_GID.cpp
    LIBRARIES EXM::ARA_EXEC
)

setup_qt_application(
    TARGET UID_GID_terminator
    SOURCES ../../common/completion_dummy.cpp
    LIBRARIES EXM::ARA_EXEC
)

# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (UID_GID rt pthread)
  target_link_libraries (UID_GID_BY_NAME rt pthread)
endif ()
