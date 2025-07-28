//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Common.hpp"

// Unit under Test
#include "Profile06_Common.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile06
{
namespace testing
{
/// @defgroup E2E_UT_Profile06_Common_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile06_Common_UT
///     :id: TS_UT_E2E_Profile06_Common
///     :status: accepted
///     :tests: PRS_E2E_EXT_00657_00001, PRS_E2E_EXT_00657_00002, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing E2E ProfileConfig_06 struct.
///
///     **Test Design**
///
///         Validate different ProfileConfig_06 configurations and check E2EChecker instances.
///
///         .. doxygengroup:: E2E_UT_Profile06_Common_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_06 with invalid minDataLength (minDataLength % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile06_Common_UT, ConfigInvalidMinDataLengthDiv8)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = static_cast<uint16_t>(cfgValid.minDataLength + 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_06 with invalid maxDataLength (maxDataLength % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile06_Common_UT, ConfigInvalidMaxDataLengthDiv8)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = static_cast<uint16_t>(cfgValid.maxDataLength - 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_06 with invalid offset (offset % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile06_Common_UT, ConfigInvalidOffsetDiv8)
{
    auto cfgInvalid   = cfgValid;
    cfgInvalid.offset = static_cast<uint16_t>(cfgValid.offset - 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_06 with invalid minDataLength (minDataLength < 128)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile06_Common_UT, ConfigInvalidSmallMinDataLength)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = HEADER_BIT_LEN - 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_06 with invalid maxDataLength/minDataLength (maxDataLength < minDataLength)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile06_Common_UT, ConfigInvalidMaxSmallerMin)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = HEADER_BIT_LEN + 8U;
    cfgInvalid.maxDataLength = HEADER_BIT_LEN;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_06 with invalid maxDataLength (maxDataLength > 32768)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile06_Common_UT, ConfigInvalidLargeMaxDataLength)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = DATALEN_BIT_MAX + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_06 with invalid maxDataLength/offset (maxDataLength - 128 < offset)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile06_Common_UT, ConfigInvalidLargeOffset)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = DATALEN_BIT_MAX;
    cfgInvalid.offset        = DATALEN_BIT_MAX - HEADER_BIT_LEN + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_06 valid**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns true.
///
/// @endverbatim
TEST(Profile06_Common_UT, ConfigValid)
{
    EXPECT_TRUE(isConfigValid(cfgValid));
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EProtector instance with ProfileConfig_06 valid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EProtector returns IE2EProtector instance.
///
/// @endverbatim
TEST(Profile06_Common_UT, CreateIE2EProtectorWithConfigValid)
{
    auto profileConfig                                 = cfgValid;
    std::unique_ptr<com::e2e::IE2EProtector> protector = createE2EProtector(profileConfig);
    EXPECT_TRUE(protector.get() != nullptr);
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EProtector instance with ProfileConfig_06 invalid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EProtector returns nullptr.
///
/// @endverbatim
TEST(Profile06_Common_UT, CreateIE2EProtectorWithConfigInValid)
{
    auto profileConfig                                 = cfgValid;
    profileConfig.minDataLength                        = static_cast<uint16_t>(profileConfig.minDataLength + 1U);
    std::unique_ptr<com::e2e::IE2EProtector> protector = createE2EProtector(profileConfig);
    EXPECT_TRUE(protector.get() == nullptr);
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EChecker instance with ProfileConfig_06 valid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EChecker returns IE2EChecker instance.
///
/// @endverbatim
TEST(Profile06_Common_UT, CreateIE2ECheckerWithConfigValid)
{
    auto profileConfig                             = cfgValid;
    std::unique_ptr<com::e2e::IE2EChecker> checker = createE2EChecker(profileConfig);
    EXPECT_TRUE(checker.get() != nullptr);
}

/// @addtogroup E2E_UT_Profile06_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EChecker instance with ProfileConfig_06 invalid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EChecker returns nullptr.
///
/// @endverbatim
TEST(Profile06_Common_UT, CreateIE2ECheckerWithConfigInValid)
{
    auto profileConfig                             = cfgValid;
    profileConfig.minDataLength                    = static_cast<uint16_t>(profileConfig.minDataLength + 1U);
    std::unique_ptr<com::e2e::IE2EChecker> checker = createE2EChecker(profileConfig);
    EXPECT_TRUE(checker.get() == nullptr);
}

} // namespace testing
} // namespace profile06
} // namespace e2e
} // namespace com
