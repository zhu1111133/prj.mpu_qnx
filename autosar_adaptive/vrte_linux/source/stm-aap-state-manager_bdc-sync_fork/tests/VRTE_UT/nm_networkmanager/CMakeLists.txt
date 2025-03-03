#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Build the unit-test.
stm_unittest(
    TARGET stm-nm-networkmanager-test
    SOURCES
        networkmanager_UT.cpp
        ${PROJECT_SOURCE_DIR}/libs/nm/src/bosch/vrte/stm/nm/networkmanager.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/logging.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/event.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/eventloop.cpp
        ${PROJECT_SOURCE_DIR}/libs/common/src/bosch/vrte/stm/stringutils.cpp
    INCLUDE_DIRS
        ${PROJECT_SOURCE_DIR}/libs/nm/include
        ${EVENT_GENERATION_DIR}
        ${PROJECT_SOURCE_DIR}/libs/eh/include
        ${PROJECT_SOURCE_DIR}/libs/common/include
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/include
    VRTE_TEST_NAME nm_networkmanager
    CTC_INI_FILE "${CTC_INI_FILE}"
)

# Configure test for ctest
add_test(NAME utest_nm_networkmanager COMMAND stm-nm-networkmanager-test)
