#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

stm_unittest(
    TARGET stm-osm-test
    SOURCES
        operationalstatemanager_UT.cpp
        ${PROJECT_SOURCE_DIR}/libs/osm/src/bosch/vrte/stm/osm/operationalstatemanager.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/logging.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/eventloop.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/event.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/stringutils.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/pluginmanager/pluginmanager.cpp
    INCLUDE_DIRS
        ${EVENT_GENERATION_DIR}
        ${PROJECT_SOURCE_DIR}/libs/common/include
        ${PROJECT_SOURCE_DIR}/libs/osm/include
        ${PROJECT_SOURCE_DIR}/libs/eh/include
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/include
    VRTE_TEST_NAME osm
    CTC_INI_FILE "${CTC_INI_FILE}"
)

# Configure tests for ctest
add_test(NAME utest_osm COMMAND stm-osm-test)

target_compile_definitions(stm-osm-test PRIVATE VRTE_UNIT_TESTING=1)
