/// @copyright : 2023-2024 Robert Bosch GmbH. All rights reserved.

#include "Common.hpp"

// Unit under Test
#include "Profile11_Common.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile11
{
namespace testing
{
/// @defgroup E2E_UT_Profile11_Common_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile11_Common_UT
///     :id: TS_UT_E2E_Profile11_Common
///     :status: accepted
///     :tests: PRS_E2E_EXT_00663_00001, PRS_E2E_EXT_00663_00003, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing E2E ProfileConfig_11 struct.
///
///     **Test Design**
///
///         Validate different ProfileConfig_11 configurations and check E2EChecker instances.
///
///         .. doxygengroup:: E2E_UT_Profile11_Common_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ProfileConfig_11 with invalid dataLength (dataLength % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid().
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidDataLengthDiv8)
{
    auto cfgInvalid       = cfgValid;
    cfgInvalid.dataLength = static_cast<uint16_t>(cfgValid.dataLength + 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ProfileConfig_11 with invalid crcOffset (crcOffset % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidCrcOffsetDiv8)
{
    auto cfgInvalid      = cfgValid;
    cfgInvalid.crcOffset = static_cast<uint16_t>(cfgValid.crcOffset - 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ProfileConfig_11 with invalid dataIdMode (dataIdMode != DATAID_NIBBLE && dataIdMode != DATAID_BOTH)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidDataIdMode)
{
    auto cfgInvalid       = cfgValid;
    cfgInvalid.dataIdMode = DataIdMode::Lower8Bit;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ProfileConfig_11 with invalid maxDeltaCounter (maxDeltaCounter > COUNTER_MAX)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidLargeDeltaCounter)
{
    auto cfgInvalid            = cfgValid;
    cfgInvalid.maxDeltaCounter = COUNTER_MAX + 1U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ProfileConfig_11 with invalid dataLength (dataLength < 24)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidSmallDataLength)
{
    auto cfgInvalid       = cfgValid;
    cfgInvalid.dataLength = HEADER_BIT_LEN - 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ProfileConfig_11 with invalid maxDataLength (maxDataLength > 32768)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidLargeDataLength)
{
    auto cfgInvalid       = cfgValid;
    cfgInvalid.dataLength = DATALEN_BIT_MAX + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ProfileConfig_11 with invalid dataLength/crcOffset (dataLength - 8 < crcOffset)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidLargeCrcOffset)
{
    auto cfgInvalid       = cfgValid;
    cfgInvalid.dataLength = DATALEN_BIT_MAX;
    cfgInvalid.crcOffset  = DATALEN_BIT_MAX;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

// TODO: is this a relevant test? we are testing test configurations.
/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check isConfigValid with valid config**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns true.
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigValid)
{
    EXPECT_TRUE(isConfigValid(cfgValid));
    EXPECT_TRUE(isConfigValid(cfgValidNibble));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EProtector instance with ProfileConfig_11 valid**
///
/// **Test Steps**
///  Call createE2EProtector.
///
/// **Expected Result**
///  createE2EProtector returns valid IE2EProtector instance.
///
/// @endverbatim
TEST(Profile11_Common_UT, CreateIE2EProtectorWithConfigValid)
{
    auto profileConfig                                 = cfgValid;
    std::unique_ptr<com::e2e::IE2EProtector> protector = createE2EProtector(profileConfig);
    EXPECT_TRUE(protector.get() != nullptr);
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EProtector instance with ProfileConfig_11 invalid**
///
/// **Test Steps**
///  Call createE2EProtector.
///
/// **Expected Result**
///  createE2EProtector returns nullptr.
///
/// @endverbatim
TEST(Profile11_Common_UT, CreateIE2EProtectorWithConfigInValid)
{
    auto profileConfig                                 = cfgValid;
    profileConfig.dataLength                           = static_cast<uint16_t>(profileConfig.dataLength + 1U);
    std::unique_ptr<com::e2e::IE2EProtector> protector = createE2EProtector(profileConfig);
    EXPECT_TRUE(protector.get() == nullptr);
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EChecker instance with ProfileConfig_11 valid**
///
/// **Test Steps**
///  Call createE2EChecker.
///
/// **Expected Result**
///  createE2EChecker returns valid IE2EChecker instance.
///
/// @endverbatim
TEST(Profile11_Common_UT, CreateIE2ECheckerWithConfigValid)
{
    auto profileConfig                             = cfgValid;
    std::unique_ptr<com::e2e::IE2EChecker> checker = createE2EChecker(profileConfig);
    EXPECT_TRUE(checker.get() != nullptr);
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EChecker instance with ProfileConfig_11 invalid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EChecker returns nullptr.
///
/// @endverbatim
TEST(Profile11_Common_UT, CreateIE2ECheckerWithConfigInValid)
{
    auto profileConfig                             = cfgValid;
    profileConfig.dataLength                       = static_cast<uint16_t>(profileConfig.dataLength + 1U);
    std::unique_ptr<com::e2e::IE2EChecker> checker = createE2EChecker(profileConfig);
    EXPECT_TRUE(checker.get() == nullptr);
}

} // namespace testing
} // namespace profile11
} // namespace e2e
} // namespace com
