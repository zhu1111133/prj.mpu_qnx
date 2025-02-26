#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

phm_sct(NAME InterfaceEXM_SCT
    SRC_FILES 
        InterfaceEXM_SCT.cpp
    INCLUDES
        ${log-framework-if_MOCK_INCLUDE_DIRS}
    LINKS
        vrte::log-framework-if
        ifexm
        exm-database-client-stub
        exm-state-client-stub
)
