//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     Unit test  for dummy: todo
/// @author    VRTE security team
/// @copyright 2021
///

#include "secoc/SecOCUtils.hpp"
#include <memory>
#include <stdlib.h>
#include <string>
#include "secoc/SecOcLogger.hpp"

#include <gmock/gmock.h> //This is a standard header file required to utilize gtest features.
#include <gtest/gtest.h> //This is a standard header file required to utilize gmock features.

using namespace bosch::vrte::sec::secoc;

/*
 * Fixture class of SecOCUtils
 */

/// @brief Unit Test of SecOCUtils
///
/// @page SecOCUtilsUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SecOCUtils Unit Test
///      :id: TS_SecOCUtils
///      :status: accepted
///
///
///      **Test Scope**
///
///          This unit test case is to verify the functionality of SecOCUtils helper functions
///
///      **Test Design**
///
///          SecOCUtils has inline helper functions which are not part of any class.
///          Entire SecOCUtils.hpp file is treated as a unit and Unit testing is carried out.
///          These are tested with GTest
///
///      **Test cases**
///
///      .. doxygenpage:: SecOCUtilsTestCases
///         :project: sec-aap-secoc
///
/// @endverbatim
/// @}
class SecOCUtils_Fixture : public ::testing::Test
{
public:
protected:
    SecOCUtils m_utils;
    SecOCUtils_Fixture()
    {
        // Initialize all basic and common inputs for test class. Or DoNothing.
        // This constructor is optional.
    }

    void SetUp()
    {
        // It is called before each test method begins.
    }

    void TearDown()
    {
        // It is called after each test method completes.
    }

    virtual ~SecOCUtils_Fixture()
    {
    }
};

/// @page SecOCUtilsTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: freshnessLengthInMsg_NoFreshness**
///        Verify whether freshnessLengthInMsg returns 0 when no freshness value is configured
/// ========= =================================================================================
/// ============================== Test Step Description Result
/// ========= =================================================================================
/// ==============================
///     1     Initialize a SecOCAuthenticatorCfg map with valid config
///     2     Invoke freshnessLengthInMsg with dataID having no freshness value freshnessLengthInMsg
///     returns 0
/// ========= =================================================================================
/// ==============================
///
/// @endverbatim
/// @}
TEST_F(SecOCUtils_Fixture, freshnessLengthInMsg_NoFreshness)
{
    uint16_t actualFreshnessLen;
    uint16_t expectedFreshnessLen = 0;
    SecOCAuthenticatorCfg authData = {0x0025, 80, 0, 0, 0};

    actualFreshnessLen = m_utils.freshnessLengthInMsg(authData);
    EXPECT_EQ(actualFreshnessLen, expectedFreshnessLen);
}
/// @page SecOCUtilsTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: freshnessLengthInMsg_NoTruncation**
///        Verify whether freshnessLengthInMsg returns full freshness length when truncated length
///        is configured as 0
/// ========= =================================================================================
/// ============================== Test Step Description Result
/// ========= =================================================================================
/// ==============================
///     1     Initialize a SecOCAuthenticatorCfg map with valid config
///     2     Invoke freshnessLengthInMsg with dataID having no truncation freshnessLengthInMsg
///     returns complete freshness value
/// ========= =================================================================================
/// ==============================
///
/// @endverbatim
/// @}
TEST_F(SecOCUtils_Fixture, freshnessLengthInMsg_NoTruncation)
{
    uint16_t actualFreshnessLen;
    uint16_t expectedFreshnessLen = 64;
    SecOCAuthenticatorCfg authData = {0x0026, 80, 0, 64, 0};

    actualFreshnessLen = m_utils.freshnessLengthInMsg(authData);
    EXPECT_EQ(actualFreshnessLen, expectedFreshnessLen);
}
/// @page SecOCUtilsTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: freshnessLengthInMsg_Truncation**
///        Verify whether freshnessLengthInMsg returns truncated freshness length when truncated
///        length is configured
/// ========= =================================================================================
/// ============================== Test Step Description Result
/// ========= =================================================================================
/// ==============================
///     1     Initialize a SecOCAuthenticatorCfg map with valid config
///     2     Invoke freshnessLengthInMsg with dataID having truncation freshnessLengthInMsg returns
///     truncated value
/// ========= =================================================================================
/// ==============================
///
/// @endverbatim
/// @}
TEST_F(SecOCUtils_Fixture, freshnessLengthInMsg_Truncation)
{
    uint16_t actualFreshnessLen;
    uint16_t expectedFreshnessLen = 40;
    SecOCAuthenticatorCfg authData = {0x0027, 80, 0, 64, 40};

    actualFreshnessLen = m_utils.freshnessLengthInMsg(authData);
    EXPECT_EQ(actualFreshnessLen, expectedFreshnessLen);
}
/// @page SecOCUtilsTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: authenticationLengthInMsg_Truncation**
///        Verify whether authenticationLengthInMsg returns truncated length when configuration
///        contains truncated value
/// ========= =================================================================================
/// ============================== Test Step Description Result
/// ========= =================================================================================
/// ==============================
///     1     Initialize a SecOCAuthenticatorCfg map with valid config
///     2     Invoke authenticationLengthInMsg with dataID having truncation
///     authenticationLengthInMsg returns truncated value
/// ========= =================================================================================
/// ==============================
///
/// @endverbatim
/// @}
TEST_F(SecOCUtils_Fixture, authenticationLengthInMsg_Truncation)
{
    uint16_t actualAuthLen;
    uint16_t expectedAuthLen = 15;
    SecOCAuthenticatorCfg authData = {0x0025, 80, 0, 64, 40};

    actualAuthLen = m_utils.authenticationLengthInMsg(authData);
    EXPECT_EQ(actualAuthLen, expectedAuthLen);
}
/// @page SecOCUtilsTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: authenticationLengthInMsg_NoTruncation**
///        Verify whether authenticationLengthInMsg returns complete length when configuration
///        contains no truncation
/// ========= =================================================================================
/// ============================== Test Step Description Result
/// ========= =================================================================================
/// ==============================
///     1     Initialize a SecOCAuthenticatorCfg map with valid config
///     2     Invoke authenticationLengthInMsg with dataID having no truncation
///     authenticationLengthInMsg returns complete value
/// ========= =================================================================================
/// ==============================
///
/// @endverbatim
/// @}
TEST_F(SecOCUtils_Fixture, authenticationLengthInMsg_NoTruncation)
{
    uint16_t actualAuthLen;
    uint16_t expectedAuthLen = 24;
    SecOCAuthenticatorCfg authData = {0x0026, 0, 0, 64, 0};

    actualAuthLen = m_utils.authenticationLengthInMsg(authData);
    EXPECT_EQ(actualAuthLen, expectedAuthLen);
}

TEST_F(SecOCUtils_Fixture, secocLogger_level)
{
    LOG_FATAL << "Log level : fatal";
    LOG_VERBOSE << "Log level : verbose";
    LOG_INFO << "Log level : info";
}
TEST_F(SecOCUtils_Fixture, ToHexNullptr)
{
    ASSERT_TRUE(util::bytes::ToHex(nullptr, 12).empty());
}

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
