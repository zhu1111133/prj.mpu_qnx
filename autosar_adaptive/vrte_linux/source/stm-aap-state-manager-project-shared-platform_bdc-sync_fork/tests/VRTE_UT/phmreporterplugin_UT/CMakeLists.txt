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
    NAME
        phmreporterplugin_UT
    SOURCES
        phmreporterplugin_UT.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/phm/phmsupervision/phmreporterplugin.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/phm/phmsupervision/phmreporter.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
    CTC_INI_FILE "${CTC_INI_FILE}"
)
