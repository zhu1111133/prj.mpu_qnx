cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(UTILS_UT_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(UTILS_SRC_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

if (ENABLE_AUTOSAR)
    build_utility()
endif (ENABLE_AUTOSAR)

add_library(utils_utl_ut_test STATIC
    ${UTILS_SRC_ROOT}/utl/stringhelper.cpp
    ${UTILS_SRC_ROOT}/utl/sourcelocation.cpp
    ${UTILS_SRC_ROOT}/utl/fileUtility.cpp
    ${UTILS_SRC_ROOT}/utl/oncetoken.cpp
    ${UTILS_SRC_ROOT}/utl/threadhelper.cpp
    ${UTILS_SRC_ROOT}/utl/uuid.cpp
    ${UTILS_SRC_ROOT}/utl/uuidv4.cpp
    ${UTILS_SRC_ROOT}/utl/hashHelper.cpp
    ${UTILS_SRC_ROOT}/utl/timehelper.cpp
    ${UTILS_SRC_ROOT}/utl/lifecyclecounter.cpp
    ${UTILS_SRC_ROOT}/utl/serialzers.cpp
    ${UTILS_SRC_ROOT}/zip/zipUtility.cpp
    ${UTILS_SRC_ROOT}/app/executable.cpp
    ${UTILS_SRC_ROOT}/app/eventservice.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/app/stub/event_stub.cpp
    ${UTILS_SRC_ROOT}/arc/archive.cpp
    ${UTILS_SRC_ROOT}/arc/tar.cpp
    ${UTILS_SRC_ROOT}/arc/tarwrapper.cpp
    ${UTILS_SRC_ROOT}/arc/archivefactoryimpl.cpp
    ${UTILS_SRC_ROOT}/autosar/aralogchannel.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/autosar/stub/log_stubs.cpp
    ${UTILS_SRC_ROOT}/cmdline/cmdline.cpp
    ${UTILS_SRC_ROOT}/debug/monkey.cpp
)
target_compile_definitions(utils_utl_ut_test PUBLIC LINUX_X86_64)
target_include_directories(utils_utl_ut_test
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/utl
        ${CMAKE_CURRENT_SOURCE_DIR}/utl/stub
        ${CMAKE_CURRENT_SOURCE_DIR}/zip/stub
        ${CMAKE_CURRENT_SOURCE_DIR}/app/stub
        ${UTILS_SRC_ROOT}/utl
        ${UTILS_SRC_ROOT}/type
        ${UTILS_SRC_ROOT}/debug
        ${UTILS_SRC_ROOT}/zip
        ${UTILS_SRC_ROOT}/app
        ${UTILS_SRC_ROOT}/com
        ${UTILS_SRC_ROOT}/arc
        ${CMAKE_CURRENT_SOURCE_DIR}/arc/stub
        ${CMAKE_CURRENT_SOURCE_DIR}/autosar/stub
        ${UTILS_SRC_ROOT}/log
        ${UTILS_SRC_ROOT}/autosar
        ${UTILS_SRC_ROOT}/cmdline
)

# --- ota_app_Utils_Utl_Tests ---
add_gtest_rabbit(
    NAME "ota_app_Utils_Utl_Tests"
    TEST_SOURCES
        ${UTILS_UT_ROOT}/utl/stringhelper_unittest.cpp
        ${UTILS_UT_ROOT}/utl/sourcelocation_unittest.cpp
        ${UTILS_UT_ROOT}/utl/fileUtility_unittest.cpp
        ${UTILS_UT_ROOT}/utl/oncetoken_unittest.cpp
        ${UTILS_UT_ROOT}/utl/threadhelper_unittest.cpp
        ${UTILS_UT_ROOT}/utl/uuid_unittest.cpp
        ${UTILS_UT_ROOT}/utl/uuidv4_unittest.cpp
        ${UTILS_UT_ROOT}/utl/hashHelper_unittest.cpp
        ${UTILS_UT_ROOT}/utl/timehelper_unittest.cpp
        ${UTILS_UT_ROOT}/utl/lifecyclecounter_unittest.cpp
        ${UTILS_UT_ROOT}/utl/serialzers_unittest.cpp
    SOURCES_UNDER_TEST
        ${UTILS_SRC_ROOT}/utl/stringhelper.cpp
        ${UTILS_SRC_ROOT}/utl/sourcelocation.cpp
        ${UTILS_SRC_ROOT}/utl/fileUtility.cpp
        ${UTILS_SRC_ROOT}/utl/oncetoken.cpp
        ${UTILS_SRC_ROOT}/utl/threadhelper.cpp
        ${UTILS_SRC_ROOT}/utl/uuid.cpp
        ${UTILS_SRC_ROOT}/utl/uuidv4.cpp
        ${UTILS_SRC_ROOT}/utl/hashHelper.cpp
        ${UTILS_SRC_ROOT}/utl/timehelper.cpp
        ${UTILS_SRC_ROOT}/utl/lifecyclecounter.cpp
        ${UTILS_SRC_ROOT}/utl/serialzers.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

# --- ota_app_Utils_Zip_Tests ---
add_gtest_rabbit(
    NAME "ota_app_Utils_Zip_Tests"
    TEST_SOURCES
        ${UTILS_UT_ROOT}/zip/zipUtility_unittest.cpp
    SOURCES_UNDER_TEST
        ${UTILS_SRC_ROOT}/zip/zipUtility.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

# --- ota_app_Utils_App_Tests ---
add_gtest_rabbit(
    NAME "ota_app_Utils_App_Tests"
    TEST_SOURCES
        ${UTILS_UT_ROOT}/app/executable_unittest.cpp
        ${UTILS_UT_ROOT}/app/eventservice_unittest.cpp
    SOURCES_UNDER_TEST
        ${UTILS_SRC_ROOT}/app/executable.cpp
        ${UTILS_SRC_ROOT}/app/eventservice.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/app/stub/event_stub.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

# --- ota_app_Utils_Arc_Tests ---
add_gtest_rabbit(
    NAME "ota_app_Utils_Arc_Tests"
    TEST_SOURCES
        ${UTILS_UT_ROOT}/arc/archive_unittest.cpp
        ${UTILS_UT_ROOT}/arc/tarwrapper_unittest.cpp
        ${UTILS_UT_ROOT}/arc/archivefactoryimpl_unittest.cpp
    SOURCES_UNDER_TEST
        ${UTILS_SRC_ROOT}/arc/archive.cpp
        ${UTILS_SRC_ROOT}/arc/tar.cpp
        ${UTILS_SRC_ROOT}/arc/tarwrapper.cpp
        ${UTILS_SRC_ROOT}/arc/archivefactoryimpl.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

# --- ota_app_Utils_Autosar_Tests ---
add_gtest_rabbit(
    NAME "ota_app_Utils_Autosar_Tests"
    TEST_SOURCES
        ${UTILS_UT_ROOT}/autosar/aralogchannel_unittest.cpp
    SOURCES_UNDER_TEST
        ${UTILS_SRC_ROOT}/autosar/aralogchannel.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/autosar/stub/log_stubs.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

# --- ota_app_Utils_Cmdline_Tests ---
add_gtest_rabbit(
    NAME "ota_app_Utils_Cmdline_Tests"
    TEST_SOURCES
        ${UTILS_UT_ROOT}/cmdline/cmdline_unittest.cpp
    SOURCES_UNDER_TEST
        ${UTILS_SRC_ROOT}/cmdline/cmdline.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

# --- ota_app_Utils_Debug_Tests ---
add_gtest_rabbit(
    NAME "ota_app_Utils_Debug_Tests"
    TEST_SOURCES
        ${UTILS_UT_ROOT}/debug/monkey_unittest.cpp
    SOURCES_UNDER_TEST
        ${UTILS_SRC_ROOT}/debug/monkey.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests
    ota_app_Utils_Utl_Tests
    ota_app_Utils_Zip_Tests
    ota_app_Utils_App_Tests
    ota_app_Utils_Arc_Tests
    ota_app_Utils_Autosar_Tests
    ota_app_Utils_Cmdline_Tests
    ota_app_Utils_Debug_Tests
)
