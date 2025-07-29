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
    EventPublisher_UT.cpp
    EventPublisherSerialized_UT.cpp
    EventSubscriber_UT.cpp
    EventSubscriberSerialized_UT.cpp
    FieldPublisherSerialized_UT.cpp
    FieldSubscriberSerialized_UT.cpp
    MethodClient_UT.cpp
    MethodClientBase_UT.cpp
    MethodClientFireForget_UT.cpp
    MethodClientSerialized_UT.cpp
    MethodClientSerializedBase_UT.cpp
    MethodClientFireForgetSerialized_UT.cpp
    MethodServer_UT.cpp
    MethodServerBase_UT.cpp
    MethodServerSerialized_UT.cpp
    MethodServerFireForget_UT.cpp
    MethodServerFireForgetSerialized_UT.cpp
    ProviderId_UT.cpp
    ProviderIdGenerator_UT.cpp
    S2SEventPublisher_UT.cpp
    S2SEventSubscriber_UT.cpp
)

target_link_libraries(${THIS_TEST_NAME}
    ara_com
    com_test_common
    pipc_tests_common
)

target_link_include_directories(${THIS_TEST_NAME}
    binding_pipc
    com_s2s
)

target_include_directories(${THIS_TEST_NAME} BEFORE PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/stubs/
)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(${CMAKE_SOURCE_DIR}/tests/common/cfg/ut_common_test.json.in test.json)
