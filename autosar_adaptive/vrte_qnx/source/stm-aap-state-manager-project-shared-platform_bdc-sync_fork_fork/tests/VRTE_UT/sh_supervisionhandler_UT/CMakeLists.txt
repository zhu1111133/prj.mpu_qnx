#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Build the unit-test.
stm_unittest(
    NAME sh_supervisionhandler_UT
    SOURCES
        supervisionhandler_UT.cpp
        ${PROJECT_SOURCE_DIR}/libs/sh/src/bosch/vrte/stm/sh/supervisionhandler.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/libs/sh/include
        ${EVENT_GENERATION_DIR}
        ${PROJECT_SOURCE_DIR}/libs/common/include
        ${PROJECT_SOURCE_DIR}/libs/eh/include
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
)
