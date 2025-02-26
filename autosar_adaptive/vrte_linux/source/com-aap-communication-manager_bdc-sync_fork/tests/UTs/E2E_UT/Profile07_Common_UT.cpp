/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#include "Profile07_Common.cpp"

#include "Common.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile07
{
namespace testing
{
///
/// @defgroup E2E_UT_Profile07_Common_tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile07_Common_UT
///     :id: TS_UT_E2E_Profile07_Common
///     :status: accepted
///     :tests: PRS_E2E_00660, SWS_CM_90433, SC_COM_E2E
///
///         **Test Design**
///
///            Testing E2E ProfileConfig_07 struct.
///
///         .. doxygengroup:: E2E_UT_Profile07_Common_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_UT_Profile07_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_07 with invalid minDataLength (minDataLength % 8 != 0)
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
TEST(Profile07_Common_UT, ConfigInvalidMinDataLengthDiv8)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = static_cast<uint16_t>(cfgValid.minDataLength + 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile07_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_07 with invalid maxDataLength (maxDataLength % 8 != 0)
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
TEST(Profile07_Common_UT, ConfigInvalidMaxDataLengthDiv8)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = static_cast<uint16_t>(cfgValid.maxDataLength - 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile07_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_07 with invalid offset (offset % 8 != 0)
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
TEST(Profile07_Common_UT, ConfigInvalidOffsetDiv8)
{
    auto cfgInvalid   = cfgValid;
    cfgInvalid.offset = static_cast<uint16_t>(cfgValid.offset - 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile07_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_07 with invalid minDataLength (minDataLength < 128)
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
TEST(Profile07_Common_UT, ConfigInvalidSmallMinDataLength)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = HEADER_BIT_LEN - 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile07_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_07 with invalid maxDataLength/minDataLength (maxDataLength < minDataLength)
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
TEST(Profile07_Common_UT, ConfigInvalidMaxSmallerMin)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = HEADER_BIT_LEN + 8U;
    cfgInvalid.maxDataLength = HEADER_BIT_LEN;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile07_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_07 with invalid maxDataLength (maxDataLength > 32768)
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
TEST(Profile07_Common_UT, ConfigInvalidLargeMaxDataLength)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = DATALEN_BIT_MAX + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile07_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_07 with invalid maxDataLength/offset (maxDataLength - 128 < offset)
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
TEST(Profile07_Common_UT, ConfigInvalidLargeOffset)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = DATALEN_BIT_MAX;
    cfgInvalid.offset        = DATALEN_BIT_MAX - HEADER_BIT_LEN + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile07_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Valid ProfileConfig_07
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
TEST(Profile07_Common_UT, ConfigValid)
{
    EXPECT_TRUE(isConfigValid(cfgValid));
}

/// @addtogroup E2E_UT_Profile07_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Members of ProfileConfig_07
///
/// **Test Steps**
///
///  Check for members of ProfileConfig_07
///
/// **Expected Result:**
///
///  The code compiles for all members mentioned in the test code,
///  meaning those members are present.
///
/// **Tests Requirements:**
///
///  PRS_E2E_00660
///
/// @endverbatim
TEST(Profile07_Common_UT, ConfigMembers)
{
    static_cast<void>(decltype(std::declval<ProfileConfig_07>().dataId)());
    static_cast<void>(decltype(std::declval<ProfileConfig_07>().offset)());
    static_cast<void>(decltype(std::declval<ProfileConfig_07>().minDataLength)());
    static_cast<void>(decltype(std::declval<ProfileConfig_07>().maxDataLength)());
    static_cast<void>(decltype(std::declval<ProfileConfig_07>().maxDeltaCounter)());
}

} // namespace testing
} // namespace profile07
} // namespace e2e
} // namespace com
