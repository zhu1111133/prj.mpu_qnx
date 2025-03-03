/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#include "Profile11_Common.cpp"

#include "Common.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile11
{
namespace testing
{

///
/// @defgroup E2E_UT_Profile11_Common_tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile11_Common_UT
///     :id: TS_UT_E2E_Profile11_Common
///     :status: accepted
///     :tests: PRS_E2E_00663, SWS_CM_90433, SC_COM_E2E
///
///         **Test Design**
///
///            Testing E2E ProfileConfig_11 struct.
///
///         .. doxygengroup:: E2E_UT_Profile11_Common_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_11 with invalid dataLength (dataLength % 8 != 0)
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
TEST(Profile11_Common_UT, ConfigInvalidDataLengthDiv8)
{
    auto cfgInvalid = cfgValid;
    cfgInvalid.dataLength = static_cast<uint16_t>(cfgValid.dataLength + 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_11 with invalid crcOffset (crcOffset % 8 != 0)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid crcOffset
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidCrcOffsetDiv8)
{
    auto cfgInvalid = cfgValid;
    cfgInvalid.crcOffset = static_cast<uint16_t>(cfgValid.crcOffset - 1U);
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_11 with invalid dataIdMode (dataIdMode != DATAID_NIBBLE && dataIdMode != DATAID_BOTH)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid dataIdMode
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidDataIdMode)
{
    auto cfgInvalid = cfgValid;
    cfgInvalid.dataIdMode = DataIdMode::LOWER_8_BIT;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_11 with invalid maxDeltaCounter (maxDeltaCounter > COUNTER_MAX)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid maxDeltaCounter
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidLargeDeltaCounter)
{
    auto cfgInvalid = cfgValid;
    cfgInvalid.maxDeltaCounter = COUNTER_MAX + 1U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_11 with invalid dataLength (dataLength < 24)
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
TEST(Profile11_Common_UT, ConfigInvalidSmallDataLength)
{
    auto cfgInvalid = cfgValid;
    cfgInvalid.dataLength = HEADER_BIT_LEN - 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_11 with invalid maxDataLength (maxDataLength > 32768)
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
TEST(Profile11_Common_UT, ConfigInvalidLargeDataLength)
{
    auto cfgInvalid = cfgValid;
    cfgInvalid.dataLength = DATALEN_BIT_MAX + 8U;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  ProfileConfig_11 with invalid dataLength/crcOffset (dataLength - 8 < crcOffset)
///
/// **Test Steps**
///
///  Call isConfigValid() with invalid dataLength/crcOffset 
///
/// **Expected Result:**
///
///  isConfigValid() method returns false
///
/// @endverbatim
TEST(Profile11_Common_UT, ConfigInvalidLargeCrcOffset)
{
    auto cfgInvalid = cfgValid;
    cfgInvalid.dataLength = DATALEN_BIT_MAX;
    cfgInvalid.crcOffset  = DATALEN_BIT_MAX;
    EXPECT_FALSE(isConfigValid(cfgInvalid));
}

/// @addtogroup E2E_UT_Profile11_Common_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Valid ProfileConfig_11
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
TEST(Profile11_Common_UT, ConfigValid)
{
    EXPECT_TRUE(isConfigValid(cfgValid));
    EXPECT_TRUE(isConfigValid(cfgValidNibble));
}

} // namespace testing
} // namespace profile11
} // namespace e2e
} // namespace com
