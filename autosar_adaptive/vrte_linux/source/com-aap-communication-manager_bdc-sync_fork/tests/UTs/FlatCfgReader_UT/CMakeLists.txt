#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        FlatCfgReader_UT.cpp
)

target_link_include_directories(${THIS_TEST_NAME}
    gateway_config
)

# We need this include because the real header is generated with flatcfg, and we do not want
# to depend on file generation steps.
target_include_directories(${THIS_TEST_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/tests/common/stubs
)

target_link_libraries (${THIS_TEST_NAME}
    ara_com
    com_test_common
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(${CMAKE_SOURCE_DIR}/tests/common/cfg/ut_common_test.json.in test.json)
