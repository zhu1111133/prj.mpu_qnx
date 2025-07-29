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
        phmrecoveryactionplugin_UT
    SOURCES
        phmrecoveryactionplugin_UT.cpp
        ${PROJECT_SOURCE_DIR}/extras/plugins/phm/phmrecoveryaction/phmrecoveryactionplugin.cpp
        # Below line with "sern_rb_stm.cpp" commented as long as we don't know how to solve the problem with
        # the order of the execution of vrteb_generate_phm() and the stm_unittest() macros. The problem
        # is that "sern_rb_stm.cpp" is a generated file which doesn't exist at the time stm_unittest()
        # is called. For the moment the content of "sern_rb_stm.cpp" is manually implemented in
        # "phmrecoveryactionplugin_UT.cpp" as a workaround.
        # ${CMAKE_CURRENT_BINARY_DIR}/_gen/ara/phm/recovery_action/InstanceSpecifiers/sern_rb_stm.cpp
    INCLUDE_DIRS
        ${PROJECT_BINARY_DIR}/_gen
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_BINARY_DIR}/flatcfg/stm_cfg
        ${ARA_PHM_RECOVERY_NOTIFICATION_MOCK_INCLUDE_DIRS}
    CTC_INI_FILE "${CTC_INI_FILE}"
)

# Trigger generation of PHM files via call of vrteb_generate_phm()
# It should generate this file ...
#    _gen/ara/phm/recovery_action/InstanceSpecifiers/sern_rb_stm.cpp
# ... which is intended to be compiled and linked for this unit test.
add_dependencies(phmrecoveryactionplugin_UT phm_supervised_entity_lib)
