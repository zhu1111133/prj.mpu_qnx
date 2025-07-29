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

# TODO:
# Gateway_UT needs to come last, not sure why
target_sources(${THIS_TEST_NAME}
    PRIVATE
        EventPublisherDelegate_UT.cpp
        EventSubscriberDelegate_UT.cpp
        MethodClientDelegate_UT.cpp
        MethodClientFireForgetDelegate_UT.cpp
        MethodClientFireForgetVoidDelegate_UT.cpp
        MethodServerDelegate_UT.cpp
        MethodServerFireForgetDelegate_UT.cpp
        MethodServerFireForgetVoidDelegate_UT.cpp
        ProxyDelegate_UT.cpp
        Runtime_UT.cpp
        SkeletonDelegate_UT.cpp
        Gateway_UT.cpp
        VerificationStatusServices_UT.cpp
)

target_link_include_directories(${THIS_TEST_NAME}
    someip_domain_gateway
    com_sd
)

# We need this include because the real header is generated with flatcfg, and we do not want
# to depend on file generation steps.
target_include_directories(${THIS_TEST_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/tests/common/stubs
    ${CMAKE_SOURCE_DIR}/tests/common/mockins
    ${CMAKE_SOURCE_DIR}/tests/common/mockins/ara/com/secoc
)

target_link_libraries(${THIS_TEST_NAME}
    ara_com
    com_test_common
    pipc_tests_common
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(${CMAKE_SOURCE_DIR}/tests/common/cfg/ut_common_test.json.in test.json)
