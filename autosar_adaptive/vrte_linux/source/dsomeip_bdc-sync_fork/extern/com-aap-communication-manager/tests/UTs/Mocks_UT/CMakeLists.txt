#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_unit_test_base()

include_directories(
    ${TEST_COMMON}
)

target_sources(${THIS_TEST_NAME}
    PRIVATE
        main.cpp
        Proxy_Mocks_UT.cpp
        Skeleton_Mocks_UT.cpp
)

target_link_libraries(${THIS_TEST_NAME}
    com_test_common
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(${CMAKE_SOURCE_DIR}/tests/common/cfg/ut_common_test.json.in test.json)