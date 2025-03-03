/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#include "Profile05_Common.cpp"

#include "Common.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile05
{
namespace testing
{
///
/// @defgroup E2E_UT_Profile05_Common_tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile05_Common_UT
///     :id: TS_UT_E2E_Profile05_Common
///     :status: accepted
///     :tests: PRS_E2E_00654, SWS_CM_90433, SC_COM_E2E
///
///         **Test Design**
///
///            Testing E2E ProfileConfig_05 struct.
///
///         .. doxygengroup:: E2E_UT_Profile05_Common_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_05 with invalid dataLength (dataLength % 8 != 0)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid dataLength
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  ProfileConfig_05 with invalid offset (offset % 8 != 0)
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
TEST(Profile05_Common_UT, ConfigInvalidOffsetDiv8)
{
    auto cfgInvalid   = cfgValid;
    cfgInvalid.offset = static_cast<uint16_t>(cfgValid.offset - 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_05 with invalid dataLength (dataLength < 24)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid dataLength
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  ProfileConfig_05 with invalid maxDataLength (maxDataLength > 32768)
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
TEST(Profile05_Common_UT, ConfigInvalidLargeDataLength)
{
    auto cfgInvalid       = cfgValid;
    cfgInvalid.dataLength = DATALEN_BIT_MAX + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_05 with invalid dataLength/offset (dataLength - 24 < offset)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid dataLength/offset
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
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
/// **Test Case:**
///
///  Valid ProfileConfig_05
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
TEST(Profile05_Common_UT, ConfigValid)
{
    EXPECT_TRUE(isConfigValid(cfgValid));
}

/// @addtogroup E2E_UT_Profile05_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Members of ProfileConfig_05
///
/// **Test Steps**
///
///  Check for members of ProfileConfig_05
///
/// **Expected Result:**
///
///  The code compiles for all members mentioned in the test code,
///  meaning those members are present.
///
/// **Tests Requirements:**
///
///  PRS_E2E_00654
///
/// @endverbatim
TEST(Profile05_Common_UT, ConfigMembers)
{
    static_cast<void>(decltype(std::declval<ProfileConfig_05>().dataId)());
    static_cast<void>(decltype(std::declval<ProfileConfig_05>().offset)());
    static_cast<void>(decltype(std::declval<ProfileConfig_05>().dataLength)());
    static_cast<void>(decltype(std::declval<ProfileConfig_05>().maxDeltaCounter)());
}

} // namespace testing
} // namespace profile05
} // namespace e2e
} // namespace com
