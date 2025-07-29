#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Build the unit-test.
stm_unittest(
    TARGET stm-common-eventloop-test
    SOURCES
        eventloop_UT.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/event.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/stringutils.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/eventloop.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/logging.cpp
    INCLUDE_DIRS
        ${EVENT_GENERATION_DIR}
        ${PROJECT_SOURCE_DIR}/libs/common/include
        ${PROJECT_SOURCE_DIR}/libs/eh/include
    VRTE_TEST_NAME common_eventloop
    CTC_INI_FILE "${CTC_INI_FILE}"
)

# Configure test for ctest
add_test(NAME utest_common_eventloop COMMAND stm-common-eventloop-test)
