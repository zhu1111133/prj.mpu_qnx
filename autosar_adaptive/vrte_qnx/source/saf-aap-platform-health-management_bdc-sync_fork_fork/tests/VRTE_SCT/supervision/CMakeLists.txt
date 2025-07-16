#===============================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------
# Copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#===============================================================================

phm_sct(NAME Supervision_SCT
    SRC_FILES 
        Supervision_SCT.cpp
    LINKS
        vrte::log-framework-if
        ifappl
        ifexm
        recovery_action_api
        supervision
        logging
        timers
)
