#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    NAME ecuresetrequestplugin_UT
    SOURCES
        ecuresetrequestplugin_UT.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/ecureset_request/ecuresetrequestplugin.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/external_interfaces/ecureset_request/ecuresetrequestpersistency.cpp
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/ara/diag/mock_ecureset.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/extras/plugins
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
    CTC_INI_FILE "${CTC_INI_FILE}"
)
