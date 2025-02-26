/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#include "Common.hpp"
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
///
/// @defgroup E2E_UT_Profile04m_Common_tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile04m_Common_UT
///     :id: TS_UT_E2E_Profile04m_Common
///     :status: accepted
///     :tests: PRS_E2E_00831, SWS_CM_90433, SC_COM_E2E
///
///         **Test Design**
///
///            Testing E2E ProfileConfig_04m struct.
///
///         .. doxygengroup:: E2E_UT_Profile04m_Common_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_04m with invalid sourceId (sourceId > 0x0FFFFFFF)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid sourceId
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  ProfileConfig_04m with invalid minDataLength (minDataLength % 8 != 0)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid minDataLength
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  ProfileConfig_04m with invalid maxDataLength (maxDataLength % 8 != 0)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid maxDataLength
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  ProfileConfig_04m with invalid offset (offset % 8 != 0)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid offset
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  ProfileConfig_04m with invalid minDataLength (minDataLength < 128)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid minDataLength
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  ProfileConfig_04m with invalid maxDataLength/minDataLength (maxDataLength < minDataLength)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid maxDataLength/minDataLength
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  ProfileConfig_04m with invalid maxDataLength (maxDataLength > 32768)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid maxDataLength
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  ProfileConfig_04m with invalid maxDataLength/offset (maxDataLength - 128 < offset)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid maxDataLength/offset
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  Valid ProfileConfig_04m
///
/// **Test Steps**
///
///  Call isConfigValid() with a valid config
///
/// **Expected Result:**
///
///  isConfigValid() method returns true
///
/// @endverbatim
TEST(Profile04m_Common_UT, ConfigValid)
{
    EXPECT_TRUE(isConfigValid(cfgValid));
}

/// @addtogroup E2E_UT_Profile04m_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Members of ProfileConfig_04m
///
/// **Test Steps**
///
///  Check for members of ProfileConfig_04m
///
/// **Expected Result:**
///
///  The code compiles for all members mentioned in the test code,
///  meaning those members are present.
///
/// @endverbatim
/// @ID{[PRS_E2E_00831]}
TEST(Profile04m_Common_UT, ConfigMembers)
{
    static_cast<void>(decltype(std::declval<ProfileConfig_04m>().dataId)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04m>().offset)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04m>().minDataLength)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04m>().maxDataLength)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04m>().maxDeltaCounter)());
}

} // namespace testing
} // namespace profile04m
} // namespace e2e
} // namespace com
