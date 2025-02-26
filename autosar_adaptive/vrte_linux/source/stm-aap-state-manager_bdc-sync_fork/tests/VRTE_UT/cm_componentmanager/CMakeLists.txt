#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Build the unit-test.
stm_unittest(
    TARGET stm-cm-componentmanager-test
    SOURCES
    componentmanager_UT.cpp
        ${PROJECT_SOURCE_DIR}/libs/cm/src/bosch/vrte/stm/cm/componentmanager.cpp
        ${PROJECT_SOURCE_DIR}/libs/cm/src/bosch/vrte/stm/cm/component.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/event.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/eventloop.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/logging.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/stringutils.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/timeoutthread.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/pluginmanager/plugin.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/libs/cm/include
        ${EVENT_GENERATION_DIR}
        ${PROJECT_SOURCE_DIR}/libs/common/include
        ${PROJECT_SOURCE_DIR}/libs/eh/include
        ${PROJECT_SOURCE_DIR}/libs/osm/include
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/include
    VRTE_TEST_NAME cm_componentmanager
    CTC_INI_FILE "${CTC_INI_FILE}"
)

# Configure test for ctest
add_test(NAME utest_cm_componentmanager COMMAND stm-cm-componentmanager-test)

target_compile_definitions(stm-cm-componentmanager-test PRIVATE VRTE_UNIT_TESTING=1)
