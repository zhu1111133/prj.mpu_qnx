#include <algorithm>

#include "gtest/gtest.h"
#include "serviceconditiontypes.hpp"

namespace {

using bosch::bsw::otaclient::checker::CheckContext;
using bosch::bsw::otaclient::checker::ExecuteChecks;
using bosch::bsw::otaclient::checker::MakeDataLengthCheck;
using bosch::bsw::otaclient::checker::MakeProgStateCheck;
using bosch::bsw::otaclient::checker::MakeSecurityCheck;
using bosch::bsw::otaclient::checker::MakeSessionCheck;
using bosch::bsw::otaclient::checker::UdsNrc;
using bosch::bsw::otaclient::checker::g_serviceStrategies;
using bosch::bsw::otaclient::checker::kNoError;

TEST(ServiceConditionCheckTest, SessionCheckPassesWhenSessionAllowed)
{
    auto check = MakeSessionCheck({0x01u, 0x02u});
    CheckContext ctx{};
    ctx.currentSession = 0x02u;

    EXPECT_EQ(check(ctx), kNoError);
}

TEST(ServiceConditionCheckTest, SessionCheckRejectsUnsupportedSession)
{
    auto check = MakeSessionCheck({0x01u});
    CheckContext ctx{};
    ctx.currentSession = 0x03u;

    EXPECT_EQ(check(ctx), UdsNrc::kServiceNotSupportedInActiveSession);
}

TEST(ServiceConditionCheckTest, SecurityCheckRejectsLowerLevel)
{
    auto check = MakeSecurityCheck(0x02u);
    CheckContext ctx{};
    ctx.currentSecLevel = 0x01u;

    EXPECT_EQ(check(ctx), UdsNrc::kSecurityAccessDenied);
}

TEST(ServiceConditionCheckTest, DataLengthCheckAcceptsRange)
{
    auto check = MakeDataLengthCheck(2u, 4u);
    CheckContext ctx{};
    ctx.reqDataLen = 3u;

    EXPECT_EQ(check(ctx), kNoError);
}

TEST(ServiceConditionCheckTest, ProgramStateCheckRejectsDisallowedMask)
{
    auto check = MakeProgStateCheck(0x02u);
    CheckContext ctx{};
    ctx.progStateMask = 0x01u;

    EXPECT_EQ(check(ctx), UdsNrc::kConditionsNotCorrect);
}

TEST(ServiceConditionCheckTest, ExecuteChecksRejectsUnknownDidForReadByIdentifier)
{
    const auto strategyIt = std::find_if(
        g_serviceStrategies.begin(),
        g_serviceStrategies.end(),
        [](const auto& strategy) { return strategy.serviceId == 0x22u; });

    ASSERT_NE(strategyIt, g_serviceStrategies.end());

    const std::uint8_t reqData[] = {0xABu, 0xCDu};
    CheckContext ctx{};
    ctx.hasData = true;
    ctx.reqDataLen = 2u;
    ctx.reqDataPtr = reqData;

    EXPECT_EQ(ExecuteChecks(*strategyIt, ctx), UdsNrc::kRequestOutOfRange);
}

}  // namespace