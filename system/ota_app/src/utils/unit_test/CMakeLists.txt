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
)
target_include_directories(utils_utl_ut_test
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/utl
        ${CMAKE_CURRENT_SOURCE_DIR}/utl/stub
        ${CMAKE_CURRENT_SOURCE_DIR}/zip/stub
        ${UTILS_SRC_ROOT}/utl
        ${UTILS_SRC_ROOT}/type
        ${UTILS_SRC_ROOT}/debug
        ${UTILS_SRC_ROOT}/zip
)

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
        ${UTILS_UT_ROOT}/zip/zipUtility_unittest.cpp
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
        ${UTILS_SRC_ROOT}/zip/zipUtility.cpp
    LIBRARIES
        utils_utl_ut_test
        int::unittest_settings
)

add_dependencies(mpc4_mcu_app_all_unit_tests ota_app_Utils_Utl_Tests)