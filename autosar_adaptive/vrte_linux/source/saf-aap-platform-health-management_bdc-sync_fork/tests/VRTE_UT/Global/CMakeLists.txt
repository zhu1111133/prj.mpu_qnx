#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

phm_ut(NAME Global_UT
    SRC_FILE 
        Global_UT.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/ISupervision.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/phm/recoverynotification/recovery_action.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api/bosch/vrte/saf/recovery/supervision/recoveryaction_skeleton.cpp
    TESTED_FILES 
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/supervision/Global.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    INCLUDES
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    )
