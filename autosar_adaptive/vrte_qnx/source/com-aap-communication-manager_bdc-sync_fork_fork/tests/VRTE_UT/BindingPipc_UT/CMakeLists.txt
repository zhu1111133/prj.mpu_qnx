#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
    ${CMAKE_SOURCE_DIR}/source/e2e/IE2EChecker.cpp
    ${CMAKE_SOURCE_DIR}/source/e2e/IE2EProtector.cpp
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

target_link_libraries(${THIS_TEST_NAME} PRIVATE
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



