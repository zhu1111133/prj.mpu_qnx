#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    NAME
        fsmupdatefgimpl_UT
    SOURCES
        fsmupdatefgimpl_UT.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/fgm/fsmupdatefg/fsmupdatefgimpl.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins/fgm/fsmupdatefg
    LIBRARIES fsmupdatefg

    CTC_INI_FILE "${CTC_INI_FILE}"
)
