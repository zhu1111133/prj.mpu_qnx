#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if(CM_ACTIVATED)
stm_unittest(
    NAME
        fsmexamplecomponent_UT
    SOURCES
        fsmexamplecomponent_UT.cpp
    LIBRARIES fsmexamplecomponent
)
endif()
