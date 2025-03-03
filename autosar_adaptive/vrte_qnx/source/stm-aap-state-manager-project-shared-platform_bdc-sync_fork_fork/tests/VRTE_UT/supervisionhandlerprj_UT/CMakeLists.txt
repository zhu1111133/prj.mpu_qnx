#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    NAME supervisionhandlerprj_UT
    SOURCES
        supervisionhandlerprj_UT.cpp
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/stm/sh/supervisionhandlerproject.cpp
        # Below line with "se_rb_stm.cpp" commented as long as we don't know how to solve the problem with
        # the order of the execution of vrteb_generate_phm() and the stm_unittest() macros. The problem
        # is that "se_rb_stm.cpp" is a generated file which doesn't exist at the time stm_unittest()
        # is called. For the moment the content of "se_rb_stm.cpp" is manually implemented in
        # "supervision_UT.cpp" as a workaround.
        #${CMAKE_CURRENT_BINARY_DIR}/_gen/ara/phm/supervised_entities/InstanceSpecifiers/se_rb_stm.cpp
    INCLUDE_DIRS
        ${PROJECT_BINARY_DIR}/_gen
        ${CORE_TYPES_INCLUDE_DIRS}
        ${ARA_PHM_MOCK_INCLUDE_DIRS}
        ${ARA_PHM_INCLUDE_DIRS}
        # Don't include entire "/tests/VRTE_UT/mocks" folder but restrict the used mocks to "/bosch/vrte/stm/sh".
        # Otherwise the original files ...
        #   - "ara/core/instance_specifier.h" from package "core-types"
        #   - "ara/phm/supervised_entity.h"   from package "ara-phm"
        # ... wouldn't be used as they are overwritten by the mocked/stubbed versions.
        # ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/bosch/vrte/stm/sh
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_SOURCE_DIR}/include
)

# Trigger generation of PHM files via call of vrteb_generate_phm()
add_dependencies(supervisionhandlerprj_UT phm_supervised_entity_lib)
