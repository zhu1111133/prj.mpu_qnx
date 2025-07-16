# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

phm_sct(NAME RecoveryNotification_SCT
    SRC_FILES 
        RecoveryNotification_SCT.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/phm/recoverynotification/recovery_action.cpp
        ${PROJECT_SOURCE_DIR}/source/ara/phm/recoverynotification/RecoveryActionImpl.cpp
    LINKS
        recovery_action_api
        logging
        vrte::com-communication-manager
        # Required transitive dependencies of communication manager
        vrte::log-framework-if
    INCLUDES
        ${log-framework-if_MOCK_INCLUDE_DIRS}
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log/ara/log
)