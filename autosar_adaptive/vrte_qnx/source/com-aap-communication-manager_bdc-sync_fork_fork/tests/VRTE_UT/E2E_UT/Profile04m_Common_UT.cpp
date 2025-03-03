//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Common.hpp"

// Unit under Test
#include "Profile04m_Common.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile04m
{
namespace testing
{
/// @defgroup E2E_UT_Profile04m_Common_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile04m_Common_UT
///     :id: TS_UT_E2E_Profile04m_Common
///     :status: accepted
///     :tests: PRS_E2E_EXT_00831_00001, PRS_E2E_EXT_00831_00002, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing E2E ProfileConfig_04m struct.
///
///     **Test Design**
///
///         Validate different ProfileConfig_04m configurations and check E2EChecker instances.
///
///         .. doxygengroup:: E2E_UT_Profile04m_Common_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04m with invalid sourceId (sourceId > 0x0FFFFFFF)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04m_Common_UT, ConfigInvalidLargeSourceId)
{
    auto cfgInvalid     = cfgValid;
    cfgInvalid.sourceId = 0x10000000;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04m with invalid minDataLength (minDataLength % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04m_Common_UT, ConfigInvalidMinDataLengthDiv8)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = 129;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04m with invalid maxDataLength (maxDataLength % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04m_Common_UT, ConfigInvalidMaxDataLengthDiv8)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = 32767;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04m with invalid offset (offset % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04m_Common_UT, ConfigInvalidOffsetDiv8)
{
    auto cfgInvalid   = cfgValid;
    cfgInvalid.offset = 7;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04m with invalid minDataLength (minDataLength < 128)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04m_Common_UT, ConfigInvalidSmallMinDataLength)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = 128 - 8;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04m with invalid maxDataLength/minDataLength (maxDataLength < minDataLength)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04m_Common_UT, ConfigInvalidMaxSmallerMin)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = 128 + 8;
    cfgInvalid.maxDataLength = 128;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04m with invalid maxDataLength (maxDataLength > 32768)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04m_Common_UT, ConfigInvalidLargeMaxDataLength)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = 32768 + 8;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04m with invalid maxDataLength/offset (maxDataLength - 128 < offset)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04m_Common_UT, ConfigInvalidLargeOffset)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = 32768;
    cfgInvalid.offset        = 32768 - 128 + 8;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04m with valid config**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns true.
///
/// @endverbatim
TEST(Profile04m_Common_UT, ConfigValid)
{
    EXPECT_TRUE(isConfigValid(cfgValid));
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Members of ProfileConfig_04m**
///
/// **Test Steps**
///  1. Check for members of ProfileConfig_04m.
///
/// **Expected Result**
///  The code compiles for all members mentioned in the test code,
///  meaning those members are present.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00831_00001]}
// @ID{[PRS_E2E_EXT_00831_00002]}
TEST(Profile04m_Common_UT, ConfigMembers)
{
    static_cast<void>(decltype(std::declval<ProfileConfig_04m>().dataId)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04m>().offset)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04m>().minDataLength)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04m>().maxDataLength)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04m>().maxDeltaCounter)());
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EProtector instance with ProfileConfig_04m valid**
///
/// **Test Steps**
///  1. Call createE2EProtector.
///
/// **Expected Result**
///  createE2EProtector returns IE2EProtector instance.
///
/// @endverbatim
TEST(Profile04m_Common_UT, CreateIE2EProtectorWithConfigValid)
{
    auto profileConfig                                 = cfgValid;
    std::unique_ptr<com::e2e::IE2EProtector> protector = createE2EProtector(profileConfig);
    EXPECT_TRUE(protector.get() != nullptr);
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EProtector instance with ProfileConfig_04m invalid**
///
/// **Test Steps**
///  1. Call createE2EProtector.
///
/// **Expected Result**
///  createE2EProtector returns nullptr.
///
/// @endverbatim
TEST(Profile04m_Common_UT, CreateIE2EProtectorWithConfigInValid)
{
    auto profileConfig                                 = cfgValid;
    profileConfig.minDataLength                        = 129;
    std::unique_ptr<com::e2e::IE2EProtector> protector = createE2EProtector(profileConfig);
    EXPECT_TRUE(protector.get() == nullptr);
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EChecker instance with ProfileConfig_04m valid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EChecker returns IE2EChecker instance.
///
/// @endverbatim
TEST(Profile04m_Common_UT, CreateIE2ECheckerWithConfigValid)
{
    auto profileConfig                             = cfgValid;
    std::unique_ptr<com::e2e::IE2EChecker> checker = createE2EChecker(profileConfig);
    EXPECT_TRUE(checker.get() != nullptr);
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EChecker instance with ProfileConfig_04m invalid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EChecker returns nullptr.
///
/// @endverbatim
TEST(Profile04m_Common_UT, CreateIE2ECheckerWithConfigInValid)
{
    auto profileConfig                             = cfgValid;
    profileConfig.minDataLength                    = 129;
    std::unique_ptr<com::e2e::IE2EChecker> checker = createE2EChecker(profileConfig);
    EXPECT_TRUE(checker.get() == nullptr);
}

} // namespace testing
} // namespace profile04m
} // namespace e2e
} // namespace com
