#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

phm_bt(
    NAME 
        StmSimulator
    SRC_FILES 
        StmSimulator.cpp
    INCLUDES
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include
    NO_DEFAULT_LINKS
    LINKS 
        rb-phm-recovery-notification
        timers
        vrte::com-communication-manager
)
