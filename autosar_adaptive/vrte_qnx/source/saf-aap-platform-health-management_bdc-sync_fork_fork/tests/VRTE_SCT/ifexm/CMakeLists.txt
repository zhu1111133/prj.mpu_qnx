#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

phm_sct(NAME InterfaceEXM_SCT
    SRC_FILES 
        InterfaceEXM_SCT.cpp
    LINKS
        vrte::log-framework-if
        ifexm
        logging
        exm-database-client-mock-lib-sct
        exm-state-client-mock-lib-sct
        $<$<STREQUAL:${CMAKE_SYSTEM_NAME},Linux>:rt>
)
