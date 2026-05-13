cmake_minimum_required(VERSION 3.21)

if(NOT DEFINED REPO_ROOT_DIR)
    get_filename_component(REPO_ROOT_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../.." ABSOLUTE)
endif()

add_library(diag_app_read_test_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_read.cpp
)

add_library(diag_app_hard_reset_test_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x11/diag_app_hard_reset.cpp
)

add_library(diag_app_soft_reset_test_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x11/diag_app_soft_reset.cpp
)

add_library(diag_app_cleardtc_test_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x14/diag_app_cleardtc.cpp
)

add_library(diag_app_reportsupportdtc_test_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x19/diag_app_reportsupportdtc.cpp
)

add_library(diag_app_secure_access_test_lib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x27/diag_app_secure_access.cpp
)


target_include_directories(diag_app_read_test_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_include_directories(diag_app_hard_reset_test_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_include_directories(diag_app_soft_reset_test_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_include_directories(diag_app_cleardtc_test_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_include_directories(diag_app_reportsupportdtc_test_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)

target_include_directories(diag_app_secure_access_test_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../0x27
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
)



target_compile_definitions(diag_app_read_test_lib PRIVATE SIOCGDRVSPEC=0x89F0)
target_compile_definitions(diag_app_hard_reset_test_lib PRIVATE SIOCGDRVSPEC=0x89F0)
target_compile_definitions(diag_app_soft_reset_test_lib PRIVATE SIOCGDRVSPEC=0x89F0)
target_compile_definitions(diag_app_cleardtc_test_lib PRIVATE SIOCGDRVSPEC=0x89F0)
target_compile_definitions(diag_app_reportsupportdtc_test_lib PRIVATE SIOCGDRVSPEC=0x89F0)
target_compile_definitions(diag_app_secure_access_test_lib PRIVATE SIOCGDRVSPEC=0x89F0)

add_gtest_rabbit(
    NAME "DiagAppReadTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_read_test.cpp
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_test_mocks.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/diag_app_read.h
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/diag_app_read.cpp
    LIBRARIES
        diag_app_read_test_lib
        int::unittest_settings
    GMOCK
)

add_gtest_rabbit(
    NAME "DiagAppHardResetTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_hard_reset_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/0x11/diag_app_hard_reset.h
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/0x11/diag_app_hard_reset.cpp
    LIBRARIES
        diag_app_hard_reset_test_lib
        int::unittest_settings
    GMOCK
)

add_gtest_rabbit(
    NAME "DiagAppSoftResetTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_soft_reset_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/0x11/diag_app_soft_reset.h
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/0x11/diag_app_soft_reset.cpp
    LIBRARIES
        diag_app_soft_reset_test_lib
        int::unittest_settings
    GMOCK
)

add_gtest_rabbit(
    NAME "DiagAppClearDtcTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_cleardtc_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/0x14/diag_app_cleardtc.h
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/0x14/diag_app_cleardtc.cpp
    LIBRARIES
        diag_app_cleardtc_test_lib
        int::unittest_settings
    GMOCK
)

add_gtest_rabbit(
    NAME "DiagAppReportSupportDtcTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_reportsupportdtc_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/0x19/diag_app_reportsupportdtc.h
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/0x19/diag_app_reportsupportdtc.cpp
    LIBRARIES
        diag_app_reportsupportdtc_test_lib
        int::unittest_settings
    GMOCK
)

add_gtest_rabbit(
    NAME "DiagAppSecurityAccessTest"
    TEST_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/diag_app_secure_access_unittest.cpp
    SOURCES_UNDER_TEST
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/0x27/diag_app_secure_access.h
        ${REPO_ROOT_DIR}/system/diag_app/ppj_fvg4_app/0x27/diag_app_secure_access.cpp
    LIBRARIES
        diag_app_secure_access_test_lib
        int::unittest_settings
    GMOCK
)



add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppReadTest)
add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppHardResetTest)
add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppSoftResetTest)
add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppClearDtcTest)
add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppReportSupportDtcTest)
add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppSecurityAccessTest)
