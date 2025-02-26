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
    LINKS
        recovery-notification-lib
        recovery_action_api

        vrte::com-communication-manager
        # Required transitive dependencies of communication manager
        vrte::exm-stateclient-lib
        vrte::log-framework-if
)