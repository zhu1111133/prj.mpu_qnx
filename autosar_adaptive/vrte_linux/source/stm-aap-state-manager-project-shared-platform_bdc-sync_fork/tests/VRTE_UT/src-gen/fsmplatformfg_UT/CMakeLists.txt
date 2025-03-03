#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    NAME
        fsmplatformfg_UT
    SOURCES
        fsmplatformfg_UT.cpp
    LIBRARIES fsmplatformfg
    CTC_INI_FILE "${CTC_INI_FILE}"
)
