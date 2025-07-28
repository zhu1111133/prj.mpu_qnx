#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

phm_sct(NAME Watchdog_SCT
    SRC_FILES 
        Watchdog_SCT.cpp
        # Adding separate cpp files instead of the object library, because mocking the device I/O calls
        # will not work when compiled DeviceIf is included
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/watchdog/WatchdogImpl.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/WatchdogImpl/
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
)

