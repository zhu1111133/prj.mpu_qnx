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
    NAME eh_eventhandler_UT
    SOURCES
        eventhandler_UT.cpp
        utesteventhandlerproject.cpp
        utesteventhandlerpublic.cpp
        ${PROJECT_SOURCE_DIR}/libs/eh/src/bosch/vrte/stm/eh/eventhandler.cpp
    HELPER_SOURCES
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/logging.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/eventloop.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/event.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/stringutils.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/thread_std.cpp
    INCLUDE_DIRS
        ${EVENT_GENERATION_DIR}
        ${PROJECT_SOURCE_DIR}/libs/common/include
        ${PROJECT_SOURCE_DIR}/libs/eh/include
        ${PROJECT_SOURCE_DIR}/libs/cm/include
        ${PROJECT_SOURCE_DIR}/libs/fgm/include
        ${PROJECT_SOURCE_DIR}/libs/nm/include
        ${PROJECT_SOURCE_DIR}/libs/smm/include
        ${PROJECT_SOURCE_DIR}/libs/ecucfg/include
        ${PROJECT_SOURCE_DIR}/libs/sh/include
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
)
