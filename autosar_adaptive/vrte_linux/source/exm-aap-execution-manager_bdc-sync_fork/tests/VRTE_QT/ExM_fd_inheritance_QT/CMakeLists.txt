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

setup_qt_application(
  TARGET FdAppA_NotReporting
  SOURCES AppA.cpp
  LIBRARIES EXM::ARA_EXEC
)

setup_qt_application(
  TARGET FdAppB_Reporting
  SOURCES AppB.cpp
  LIBRARIES EXM::ARA_EXEC
  INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

setup_qt_application(
  TARGET FdAppB_ReportingSM
  SOURCES AppC.cpp
  LIBRARIES EXM::ARA_EXEC
  INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (FdAppA_NotReporting rt pthread)
  target_link_libraries (FdAppB_Reporting    rt pthread)
  target_link_libraries (FdAppB_ReportingSM  rt pthread)
endif ()
