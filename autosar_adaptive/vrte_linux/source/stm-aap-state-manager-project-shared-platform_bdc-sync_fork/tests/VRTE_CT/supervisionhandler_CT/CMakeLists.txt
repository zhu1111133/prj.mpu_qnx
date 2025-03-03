#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

stm_unittest(
    NAME supervisionhandler_CT
    TYPE CT
    SOURCES
        supervisionhandler_CT.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/sh/supervisionhandlerproject.cpp
        # Below line with "se_rb_stm.cpp" commented as long as we don't know how to solve the problem with
        # the order of the execution of vrteb_generate_phm() and the stm_unittest() macros. The problem
        # is that "se_rb_stm.cpp" is a generated file which doesn't exist at the time stm_unittest()
        # is called. For the moment the content of "se_rb_stm.cpp" is manually implemented in
        # "supervision_UT.cpp" as a workaround.
        #${CMAKE_CURRENT_BINARY_DIR}/_gen/ara/phm/supervised_entities/InstanceSpecifiers/se_rb_stm.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/eventhandlerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/eh/externalinterfacefactory.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/cm/componentmanagerproject.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/cm/componentgroup.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/sm/startupmanagerproject.cpp
    INCLUDE_DIRS
        ${PROJECT_BINARY_DIR}/_gen
        ${PROJECT_SOURCE_DIR}/include
        ${CORE_TYPES_INCLUDE_DIRS}
        ${ARA_PHM_MOCK_INCLUDE_DIRS}
        ${ARA_PHM_INCLUDE_DIRS}
    LIBRARIES
        stm-generic
        execution-manager       # for exm::Thread
        $<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>

    CTC_INI_FILE "${CTC_INI_FILE}"
)

# Trigger generation of PHM files via call of vrteb_generate_phm()
add_dependencies(supervisionhandler_CT phm_supervised_entity_lib)
