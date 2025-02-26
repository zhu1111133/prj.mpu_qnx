# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

setup_unit_test_base()

target_sources(${THIS_TEST_NAME}
    PRIVATE
    com_error_domain_UT.cpp
    e2e_error_domain_UT.cpp
    exceptions_UT.cpp    
    InstanceIdentifier_UT.cpp
    IProxyEvent_UT.cpp
    LegacyRuntime_UT.cpp
    ProxyEvent_UT.cpp
    ProxyField_UT.cpp
    ProxyMethod_UT.cpp
    runtime_UT.cpp
    SamplePtr_UT.cpp
    SkeletonEvent_UT.cpp
    SkeletonField_UT.cpp
    SkeletonMethod_UT.cpp 
    Types_UT.cpp
)

target_link_libraries(${THIS_TEST_NAME}
    com_test_common
    pipc_tests_common
)

target_link_include_directories(${THIS_TEST_NAME} ara_com)

add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})
configure_file(${CMAKE_SOURCE_DIR}/tests/common/cfg/ut_common_test.json.in test.json)
