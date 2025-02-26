# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
        Proxy_UT.cpp
        ProxyFactoryIpc_UT.cpp
        ProxyFactorySomeip_UT.cpp
        SkeletonFactoryIpc_UT.cpp
        SkeletonFactorySomeIp_UT.cpp
        SkeletonWithMethods_UT.cpp
)

target_link_include_directories(${THIS_TEST_NAME}
    binding
    com_s2s
    com_sd
)

target_link_include_directories(${THIS_TEST_NAME}
    binding_pipc
    service_deployment
)

target_link_libraries(${THIS_TEST_NAME}
    ara_com
    com_config
    com_test_common
    pipc_tests_common
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(${CMAKE_SOURCE_DIR}/tests/common/cfg/ut_common_test.json.in test.json)
