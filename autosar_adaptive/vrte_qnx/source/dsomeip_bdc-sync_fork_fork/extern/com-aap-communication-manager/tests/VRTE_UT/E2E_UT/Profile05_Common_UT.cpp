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
#include "Profile05_Common.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile05
{
namespace testing
{
/// @defgroup E2E_UT_Profile05_Common_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile05_Common_UT
///     :id: TS_UT_E2E_Profile05_Common
///     :status: accepted
///     :tests: PRS_E2E_EXT_00654_00001, PRS_E2E_EXT_00654_00002, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing E2E ProfileConfig_05 struct.
///
///     **Test Design**
///
///         Validate different ProfileConfig_05 configurations and check E2EChecker instances.
///
///         .. doxygengroup:: E2E_UT_Profile05_Common_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_05 with invalid dataLength (dataLength % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile05_Common_UT, ConfigInvalidDataLengthDiv8)
{
    auto cfgInvalid       = cfgValid;
    cfgInvalid.dataLength = static_cast<uint16_t>(cfgValid.dataLength + 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_05 with invalid offset (offset % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile05_Common_UT, ConfigInvalidOffsetDiv8)
{
    auto cfgInvalid   = cfgValid;
    cfgInvalid.offset = static_cast<uint16_t>(cfgValid.offset - 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_05 with invalid dataLength (dataLength < 24)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile05_Common_UT, ConfigInvalidSmallDataLength)
{
    auto cfgInvalid       = cfgValid;
    cfgInvalid.dataLength = HEADER_BIT_LEN - 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_05 with invalid maxDataLength (maxDataLength > 32768)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile05_Common_UT, ConfigInvalidLargeDataLength)
{
    auto cfgInvalid       = cfgValid;
    cfgInvalid.dataLength = DATALEN_BIT_MAX + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_05 with invalid dataLength/offset (dataLength - 24 < offset)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile05_Common_UT, ConfigInvalidLargeOffset)
{
    auto cfgInvalid       = cfgValid;
    cfgInvalid.dataLength = DATALEN_BIT_MAX;
    cfgInvalid.offset     = DATALEN_BIT_MAX - HEADER_BIT_LEN + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_05 with valid config**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns true.
///
/// @endverbatim
TEST(Profile05_Common_UT, ConfigValid)
{
    EXPECT_TRUE(isConfigValid(cfgValid));
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Members of ProfileConfig_05**
///
/// **Test Steps**
///  1. Check for members of ProfileConfig_05.
///
/// **Expected Result**
///  The code compiles for all members mentioned in the test code,
///  meaning those members are present.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00654_00001]}
// @ID{[PRS_E2E_EXT_00654_00002]}
TEST(Profile05_Common_UT, ConfigMembers)
{
    static_cast<void>(decltype(std::declval<ProfileConfig_05>().dataId)());
    static_cast<void>(decltype(std::declval<ProfileConfig_05>().offset)());
    static_cast<void>(decltype(std::declval<ProfileConfig_05>().dataLength)());
    static_cast<void>(decltype(std::declval<ProfileConfig_05>().maxDeltaCounter)());
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EProtector instance with ProfileConfig_05 valid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EProtector returns IE2EProtector instance.
///
/// @endverbatim
TEST(Profile05_Common_UT, CreateIE2EProtectorWithConfigValid)
{
    auto profileConfig                                 = cfgValid;
    std::unique_ptr<com::e2e::IE2EProtector> protector = createE2EProtector(profileConfig);
    EXPECT_TRUE(protector.get() != nullptr);
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EProtector instance with ProfileConfig_05 invalid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EProtector returns nullptr.
///
/// @endverbatim
TEST(Profile05_Common_UT, CreateIE2EProtectorWithConfigInValid)
{
    auto profileConfig                                 = cfgValid;
    profileConfig.dataLength                           = static_cast<uint16_t>(profileConfig.dataLength + 1U);
    std::unique_ptr<com::e2e::IE2EProtector> protector = createE2EProtector(profileConfig);
    EXPECT_TRUE(protector.get() == nullptr);
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EChecker instance with ProfileConfig_05 valid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EChecker returns IE2EChecker instance.
///
/// @endverbatim
TEST(Profile05_Common_UT, CreateIE2ECheckerWithConfigValid)
{
    auto profileConfig                             = cfgValid;
    std::unique_ptr<com::e2e::IE2EChecker> checker = createE2EChecker(profileConfig);
    EXPECT_TRUE(checker.get() != nullptr);
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EChecker instance with ProfileConfig_05 invalid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EChecker returns nullptr.
///
/// @endverbatim
TEST(Profile05_Common_UT, CreateIE2ECheckerWithConfigInValid)
{
    auto profileConfig                             = cfgValid;
    profileConfig.dataLength                       = static_cast<uint16_t>(profileConfig.dataLength + 1U);
    std::unique_ptr<com::e2e::IE2EChecker> checker = createE2EChecker(profileConfig);
    EXPECT_TRUE(checker.get() == nullptr);
}

} // namespace testing
} // namespace profile05
} // namespace e2e
} // namespace com
