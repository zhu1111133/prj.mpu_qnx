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

# Create executable for AppA application
setup_qt_application(
  TARGET SigStopAppA
  SOURCES AppA.cpp
  LIBRARIES EXM::ARA_EXEC
  INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

setup_qt_application(
  TARGET SigStopAppB
  SOURCES AppB.cpp
  LIBRARIES EXM::ARA_EXEC
  INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

target_include_directories(SigStopAppB PRIVATE ${EM_APPL}/tests/common )

# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (SigStopAppA rt pthread)
  target_link_libraries (SigStopAppB rt pthread)
endif ()