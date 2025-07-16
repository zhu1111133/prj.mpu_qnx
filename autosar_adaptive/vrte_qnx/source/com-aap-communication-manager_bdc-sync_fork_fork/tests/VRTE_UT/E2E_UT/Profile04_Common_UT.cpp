/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#include "Common.hpp"

// Unit under Test
#include "Profile04_Common.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile04
{
namespace testing
{
/// @defgroup E2E_UT_Profile04_Common_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile04_Common_UT
///     :id: TS_UT_E2E_Profile04_Common
///     :status: accepted
///     :tests: PRS_E2E_EXT_00651_00001, PRS_E2E_EXT_00651_00002, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing E2E ProfileConfig_04 struct.
///
///     **Test Design**
///
///         Validate ProfileConfig_04 configurations and check E2EChecker instances.
///
///         .. doxygengroup:: E2E_UT_Profile04_Common_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04 with invalid minDataLength (minDataLength % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04_Common_UT, ConfigInvalidMinDataLengthDiv8)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = static_cast<uint16_t>(cfgValid.minDataLength + 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04 with invalid maxDataLength (maxDataLength % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04_Common_UT, ConfigInvalidMaxDataLengthDiv8)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = static_cast<uint16_t>(cfgValid.maxDataLength - 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04 with invalid offset (offset % 8 != 0)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04_Common_UT, ConfigInvalidOffsetDiv8)
{
    auto cfgInvalid   = cfgValid;
    cfgInvalid.offset = static_cast<uint16_t>(cfgValid.offset - 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04 with invalid minDataLength (minDataLength < 128)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04_Common_UT, ConfigInvalidSmallMinDataLength)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = HEADER_BIT_LEN - 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04 with invalid maxDataLength/minDataLength (maxDataLength < minDataLength)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04_Common_UT, ConfigInvalidMaxSmallerMin)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.minDataLength = HEADER_BIT_LEN + 8U;
    cfgInvalid.maxDataLength = HEADER_BIT_LEN;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04 with invalid maxDataLength (maxDataLength > 32768)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04_Common_UT, ConfigInvalidLargeMaxDataLength)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = DATALEN_BIT_MAX + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileConfig_04 with invalid maxDataLength/offset (maxDataLength - 128 < offset)**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns false.
///
/// @endverbatim
TEST(Profile04_Common_UT, ConfigInvalidLargeOffset)
{
    auto cfgInvalid          = cfgValid;
    cfgInvalid.maxDataLength = DATALEN_BIT_MAX;
    cfgInvalid.offset        = DATALEN_BIT_MAX - HEADER_BIT_LEN + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Valid ProfileConfig_04**
///
/// **Test Steps**
///  1. Call isConfigValid.
///
/// **Expected Result**
///  isConfigValid returns true.
///
/// @endverbatim
TEST(Profile04_Common_UT, ConfigValid)
{
    for (uint16_t min = HEADER_BIT_LEN; min < DATALEN_BIT_MAX; min = static_cast<uint16_t>(min + 80u))
    {
        for (uint16_t max = min; max <= DATALEN_BIT_MAX; max = static_cast<uint16_t>(max + 80u))
        {
            auto profileConfig          = cfgValid;
            profileConfig.minDataLength = min;
            profileConfig.maxDataLength = max;
            {
                EXPECT_TRUE(isConfigValid(profileConfig));
            }
            {
                profileConfig.offset = static_cast<uint16_t>(max - HEADER_BIT_LEN);
                EXPECT_TRUE(isConfigValid(profileConfig));
            }
        }
    }
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Members of ProfileConfig_04**
///
/// **Test Steps**
///  1. Check for members of ProfileConfig_04.
///
/// **Expected Result**
///  The code compiles for all members mentioned in the test code,
///  meaning those members are present.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00651_00001]}
// @ID{[PRS_E2E_EXT_00651_00002]}
TEST(Profile04_Common_UT, ConfigMembers)
{
    static_cast<void>(decltype(std::declval<ProfileConfig_04>().dataId)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04>().offset)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04>().minDataLength)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04>().maxDataLength)());
    static_cast<void>(decltype(std::declval<ProfileConfig_04>().maxDeltaCounter)());
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EProtector instance with ProfileConfig_04 valid**
///
/// **Test Steps**
///  1. Call createE2EProtector.
///
/// **Expected Result**
///  createE2EProtector returns IE2EProtector instance.
///
/// @endverbatim
TEST(Profile04_Common_UT, CreateIE2EProtectorWithConfigValid)
{
    auto profileConfig                                 = cfgValid;
    std::unique_ptr<com::e2e::IE2EProtector> protector = createE2EProtector(profileConfig);
    EXPECT_TRUE(protector.get() != nullptr);
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EProtector instance with ProfileConfig_04 invalid**
///
/// **Test Steps**
///  1. Call createE2EProtector.
///
/// **Expected Result**
///  createE2EProtector returns nullptr.
///
/// @endverbatim
TEST(Profile04_Common_UT, CreateIE2EProtectorWithConfigInValid)
{
    auto profileConfig                                 = cfgValid;
    profileConfig.minDataLength                        = static_cast<uint16_t>(profileConfig.minDataLength + 1U);
    std::unique_ptr<com::e2e::IE2EProtector> protector = createE2EProtector(profileConfig);
    EXPECT_TRUE(protector.get() == nullptr);
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EChecker instance with ProfileConfig_04 valid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EChecker returns IE2EChecker instance.
///
/// @endverbatim
TEST(Profile04_Common_UT, CreateIE2ECheckerWithConfigValid)
{
    auto profileConfig                             = cfgValid;
    std::unique_ptr<com::e2e::IE2EChecker> checker = createE2EChecker(profileConfig);
    EXPECT_TRUE(checker.get() != nullptr);
}

/// @addtogroup E2E_UT_Profile04_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: IE2EChecker instance with ProfileConfig_04 invalid**
///
/// **Test Steps**
///  1. Call createE2EChecker.
///
/// **Expected Result**
///  createE2EChecker returns nullptr.
///
/// @endverbatim
TEST(Profile04_Common_UT, CreateIE2ECheckerWithConfigInValid)
{
    auto profileConfig                             = cfgValid;
    profileConfig.minDataLength                    = static_cast<uint16_t>(profileConfig.minDataLength + 1U);
    std::unique_ptr<com::e2e::IE2EChecker> checker = createE2EChecker(profileConfig);
    EXPECT_TRUE(checker.get() == nullptr);
}

} // namespace testing
} // namespace profile04
} // namespace e2e
} // namespace com
