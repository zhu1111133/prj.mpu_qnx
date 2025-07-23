# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  Copyright (c) 2022-2024 ETAS GmbH & DENSO Corporation. All rights reserved.
# 
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

setup_unit_test_base()

# TODO:
# Gateway_UT needs to come last, not sure why
target_sources(${THIS_TEST_NAME}
    PRIVATE
        DelegateSecOCTypes_UT.cpp
        EventPublisherDelegate_UT.cpp
        EventSubscriberDelegate_UT.cpp
        Main_UT.cpp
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

target_include_directories(${THIS_TEST_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/tests/common/mockins
    ${CMAKE_SOURCE_DIR}/tests/common/mockins/ara/com/secoc
)

target_link_include_directories(${THIS_TEST_NAME}
    someip_domain_gateway
    com_sd
)

# We need this include because the real header is generated with flatcfg, and we do not want
# to depend on file generation steps.
target_include_directories(${THIS_TEST_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/tests/common/stubs
)

target_link_libraries(${THIS_TEST_NAME} PRIVATE
    ara_com
    com_test_common
    pipc_tests_common
    com_iam
)

add_dependencies(${THIS_TEST_NAME}
    pipc
    com-communication-manager
)
