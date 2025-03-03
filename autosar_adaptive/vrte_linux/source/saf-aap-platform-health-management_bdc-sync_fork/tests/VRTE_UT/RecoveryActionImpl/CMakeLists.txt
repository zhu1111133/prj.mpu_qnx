#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

phm_ut(NAME RecoveryActionImpl_UT
    SRC_FILE 
        RecoveryActionImpl_UT.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api/bosch/vrte/saf/recovery/supervision/recoveryaction_skeleton.cpp
    TESTED_FILES 
        ${PROJECT_SOURCE_DIR}/source/ara/phm/recoverynotification/RecoveryActionImpl.cpp
    INCLUDES 
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api
    )
