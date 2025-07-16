#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_component_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        FindServiceDispatcher_CT.cpp
)

target_link_libraries(${THIS_TEST_NAME}
    ara_com
    com_config
    com_test_common
    com_sd
    com_utils
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(${CMAKE_SOURCE_DIR}/tests/common/cfg/ut_common_test.json.in test.json)
