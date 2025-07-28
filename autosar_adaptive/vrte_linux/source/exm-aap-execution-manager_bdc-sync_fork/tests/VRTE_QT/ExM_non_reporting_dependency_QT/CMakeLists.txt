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

set(EXM_ARA_EXEC_LIB           "${CMAKE_SOURCE_DIR}/_bin/lib/librb-ara-exec.so")
message(STATUS "EXM_ARA_EXEC_LIB =         ${EXM_ARA_EXEC_LIB}")

# Create executable for AppA
setup_qt_application(
    TARGET AppA
    SOURCES AppA.cpp
)

# Create executable for AppB
setup_qt_application(
    TARGET AppB
    SOURCES AppB.cpp
)

# Create executable for AppC
setup_qt_application(
    TARGET AppC
    SOURCES AppC.cpp
)

# Create executable for AppD
setup_qt_application(
    TARGET AppD
    SOURCES AppD.cpp
)

# Create executable for completion dummy
setup_qt_application(
    TARGET NonReportingDependency_completion
    SOURCES ../../common/completion_dummy.cpp
    LIBRARIES EXM::ARA_EXEC_SHARED
)

# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (AppA rt pthread)
  target_link_libraries (AppB rt pthread)
  target_link_libraries (AppC rt pthread)
  target_link_libraries (AppD rt pthread)
endif ()

# install all apps
install (FILES     ${EXM_ARA_EXEC_LIB}     DESTINATION tests/VRTE_QT/${THIS_TEST_NAME})
