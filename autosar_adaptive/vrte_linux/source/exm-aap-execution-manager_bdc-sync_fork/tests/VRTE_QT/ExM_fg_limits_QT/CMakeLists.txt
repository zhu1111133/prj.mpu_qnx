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
    TARGET fg_limits
    SOURCES main.cpp fg_limits.cpp
    LIBRARIES EXM::ARA_EXEC EXM::LOG EXM::STATE_CLIENT ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

setup_qt_application(
    TARGET periodic_reporting
    SOURCES periodic_reporting.cpp
    LIBRARIES EXM::ARA_EXEC EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

setup_qt_application(
    TARGET one_shot_not_reporting
    SOURCES one_shot_not_reporting.cpp
)
    
# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (fg_limits rt pthread)
  target_link_libraries (periodic_reporting rt pthread)
  target_link_libraries (one_shot_not_reporting rt pthread)
endif ()

if(NOT ${LOGGER_TYPE} STREQUAL "ARALOG")
    install (TARGETS mock_librb-aralog DESTINATION tests/VRTE_QT/${THIS_TEST_NAME} COMPONENT VRTE_QT PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endif()

#TODO: Currently, ctest assumes that the element under test terminates with 0 at some point.
# It would be necessary to either change that to a regex (looking for TEST_PASSED), or shutdown EXMD at some point.
