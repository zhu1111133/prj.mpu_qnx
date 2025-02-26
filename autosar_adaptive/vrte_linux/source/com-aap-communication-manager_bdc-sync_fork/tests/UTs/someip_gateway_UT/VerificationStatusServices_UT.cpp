/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// COM mockins
#include "mockins/ara/com/secoc/impl_type_overridestatus.h"
#include "mockins/ara/com/secoc/impl_type_verificationstatuscontainer.h"
#include "mockins/ara/com/secoc/impl_type_verificationstatusresult.h"
#include "mockins/ara/com/secoc/verificationstatus_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbydataid_skeleton.h"
#include "mockins/ara/com/secoc/verificationstatusconfigurationbyfreshnessid_skeleton.h"

#define private public
#define protected public
#include "VerificationStatusServices.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using namespace ::testing;

class VerificationStatusServices_UT : public ::testing::Test
{
public:
    /** @brief Unit Under Test. */
    VerificationStatusConfigurationByDataId configurationByDataId;
    VerificationStatusConfigurationByFreshnessId configurationByFreshnessId;
};

/** @test Test registerCallBacks. */
TEST_F(VerificationStatusServices_UT, registerCallBacks)
{
    MockFunction<void(uint16_t, OverrideStatus, uint8_t)> callbackForDataId;
    MockFunction<void(uint16_t, OverrideStatus, uint8_t)> callbackForFreshnessId;

    EXPECT_CALL(callbackForDataId, Call(1, OverrideStatus::kSecOcOverrideDropUntilNotice, 2)).Times(1);
    EXPECT_CALL(callbackForFreshnessId, Call(3, OverrideStatus::kSecOcOverrideSkipUntilLimit, 4)).Times(1);

    configurationByDataId.registerOverrideCallBack(callbackForDataId.AsStdFunction());
    configurationByFreshnessId.registerOverrideCallBack(callbackForFreshnessId.AsStdFunction());

    configurationByDataId.VerifyStatusOverride(1, OverrideStatus::kSecOcOverrideDropUntilNotice, 2);
    configurationByFreshnessId.VerifyStatusOverride(3, OverrideStatus::kSecOcOverrideSkipUntilLimit, 4);
}
} // namespace testing
} // namespace someip
} // namespace com
