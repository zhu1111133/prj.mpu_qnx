#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

phm_sct(NAME Recovery_SCT
    SRC_FILES 
        Recovery_SCT.cpp
    	${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/recovery/Notification.cpp
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/recovery/RecoveryProxyWrapper.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/phm/recoverynotification/recovery_action.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api/bosch/vrte/saf/recovery/supervision/recoveryaction_proxy.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api/bosch/vrte/saf/recovery/supervision/recoveryaction_skeleton.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/com_api
)
