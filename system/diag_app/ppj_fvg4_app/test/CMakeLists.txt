cmake_minimum_required(VERSION 3.21)

add_library(diag_app_test STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_read.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x11/diag_app_hard_reset.cpp
)

add_library(diag_app_soft_reset_test STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x11/diag_app_soft_reset.cpp
)

add_library(diag_app_cleardtc_test STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x14/diag_app_cleardtc.cpp
)

add_library(diag_app_reportsupportdtc_test STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x19/diag_app_reportsupportdtc.cpp
)

add_library(diag_app_secure_access_test STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x27/diag_app_secure_access.cpp
)

target_include_directories(diag_app_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_include_directories(diag_app_soft_reset_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_include_directories(diag_app_cleardtc_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_include_directories(diag_app_reportsupportdtc_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_include_directories(diag_app_secure_access_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x27
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_compile_definitions(diag_app_test PRIVATE SIOCGDRVSPEC=0x89F0)
target_compile_definitions(diag_app_soft_reset_test PRIVATE SIOCGDRVSPEC=0x89F0)
target_compile_definitions(diag_app_cleardtc_test PRIVATE SIOCGDRVSPEC=0x89F0)
target_compile_definitions(diag_app_reportsupportdtc_test PRIVATE SIOCGDRVSPEC=0x89F0)
target_compile_definitions(diag_app_secure_access_test PRIVATE SIOCGDRVSPEC=0x89F0)

add_gtest_rabbit(
    NAME "DiagAppTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_read_test.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_hard_reset_unittest.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_test_mocks.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_read.h
        ${CMAKE_CURRENT_LIST_DIR}/../diag_app_read.cpp
        ${CMAKE_CURRENT_LIST_DIR}/../0x11/diag_app_hard_reset.h
        ${CMAKE_CURRENT_LIST_DIR}/../0x11/diag_app_hard_reset.cpp
    LIBRARIES
        diag_app_test
        int::unittest_settings
    GMOCK
)

add_gtest_rabbit(
    NAME "DiagAppSoftResetTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_soft_reset_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../0x11/diag_app_soft_reset.h
        ${CMAKE_CURRENT_LIST_DIR}/../0x11/diag_app_soft_reset.cpp
    LIBRARIES
        diag_app_soft_reset_test
        int::unittest_settings
    GMOCK
)

add_gtest_rabbit(
    NAME "DiagAppClearDtcTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_cleardtc_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../0x14/diag_app_cleardtc.h
        ${CMAKE_CURRENT_LIST_DIR}/../0x14/diag_app_cleardtc.cpp
    LIBRARIES
        diag_app_cleardtc_test
        int::unittest_settings
    GMOCK
)

add_gtest_rabbit(
    NAME "DiagAppReportSupportDtcTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_reportsupportdtc_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../0x19/diag_app_reportsupportdtc.h
        ${CMAKE_CURRENT_LIST_DIR}/../0x19/diag_app_reportsupportdtc.cpp
    LIBRARIES
        diag_app_reportsupportdtc_test
        int::unittest_settings
    GMOCK
)

add_gtest_rabbit(
    NAME "DiagAppSecurityAccessTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_secure_access_unittest.cpp
    SOURCES_UNDER_TEST
        ${CMAKE_CURRENT_LIST_DIR}/../0x27/diag_app_secure_access.h
        ${CMAKE_CURRENT_LIST_DIR}/../0x27/diag_app_secure_access.cpp
    LIBRARIES
        diag_app_secure_access_test
        int::unittest_settings
    GMOCK
)

add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppTest)
add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppSoftResetTest)
add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppClearDtcTest)
add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppReportSupportDtcTest)
add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppSecurityAccessTest)