# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

phm_ut(NAME Notification_UT
    SRC_FILE 
        Notification_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/timers/TimeConversion.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/recovery/Notification.cpp
    INCLUDES
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
)
