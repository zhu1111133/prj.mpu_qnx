//========================================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// This file is property of Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=======================================================================================================

// COM mockins
#include "mockins/ara/com/secoc/impl_type_overridestatus.h"
#include "mockins/ara/com/secoc/verificationstatus_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbydataid_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbyfreshnessid_skeleton.h"

#define private public
#define protected public
#include "VerificationStatusServices.hpp"
#undef private
#undef protected

#include "utils/MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using namespace ara::com::secoc;
using namespace ::testing;

/// @defgroup VerificationStatusServices_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: VerificationStatusServices_UT
///     :id: TS_UT_VerificationStatusServices
///     :status: accepted
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of VerificationStatusServices.
///
///     **Test Design**
///
///         Construct a new VerificationStatusServices instance and call the various member functions.
///
///     .. doxygengroup:: VerificationStatusServices_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class VerificationStatusServices_UT : public ::testing::Test
{
public:
    /** @brief Unit Under Test. */
    VerificationStatusConfigurationByDataId configurationByDataId;
    VerificationStatusConfigurationByFreshnessId configurationByFreshnessId;
};

/// @addtogroup VerificationStatusServices_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test registerCallBacks.**
///
/// **Test Steps**
///  1. Register override callbacks for configuration by dataId and configuration by freshnessId
///  2. Call VerifyStatusOverride on the configuration by dataId with kSecOcOverrideDropUntilNotice set to 2
///  3. Call VerifyStatusOverride on the configuration by freshnessId with kSecOcOverrideSkipUntilLimit set to 4
///
/// **Expected Result**
///  1. Expect operator() to be called on callbackForDataId with kSecOcOverrideDropUntilNotice and 2
///  2. Expect operator() to be called on configurationByFreshnessId with kSecOcOverrideSkipUntilLimit and 4
///
/// @endverbatim
TEST_F(VerificationStatusServices_UT, registerCallBacks)
{
    MockFunctionWrapper<void(uint16_t, OverrideStatus, uint8_t)> callbackForDataId;
    MockFunctionWrapper<void(uint16_t, OverrideStatus, uint8_t)> callbackForFreshnessId;

    EXPECT_CALL(callbackForDataId, Call(1, OverrideStatus::kSecOcOverrideDropUntilNotice, 2)).Times(1);
    EXPECT_CALL(callbackForFreshnessId, Call(3, OverrideStatus::kSecOcOverrideSkipUntilLimit, 4)).Times(1);

    configurationByDataId.registerOverrideCallBack(callbackForDataId.asCommand());
    configurationByFreshnessId.registerOverrideCallBack(callbackForFreshnessId.asCommand());

    configurationByDataId.VerifyStatusOverride(1, OverrideStatus::kSecOcOverrideDropUntilNotice, 2);
    configurationByFreshnessId.VerifyStatusOverride(3, OverrideStatus::kSecOcOverrideSkipUntilLimit, 4);
}
} // namespace testing
} // namespace someip
} // namespace com
