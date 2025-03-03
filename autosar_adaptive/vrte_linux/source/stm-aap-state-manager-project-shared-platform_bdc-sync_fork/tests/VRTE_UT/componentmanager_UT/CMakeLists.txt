#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    NAME componentmanager_UT
    SOURCES
        componentmanager_UT.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/cm/componentmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/cm/componentgroup.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
    CTC_INI_FILE "${CTC_INI_FILE}"
)
