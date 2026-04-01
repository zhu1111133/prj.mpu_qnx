#include <cstdint>
#include <algorithm>

#include "gtest/gtest.h"
#include "stub/serviceconditiontypes.hpp"

namespace {

using bosch::bsw::otaclient::checker::CheckContext;
using bosch::bsw::otaclient::checker::ExecuteChecks;
using bosch::bsw::otaclient::checker::MakeDataLengthCheck;
using bosch::bsw::otaclient::checker::MakeSecurityCheck;
using bosch::bsw::otaclient::checker::MakeSessionCheck;
using bosch::bsw::otaclient::checker::UdsNrc;
using bosch::bsw::otaclient::checker::g_serviceStrategies;
using bosch::bsw::otaclient::checker::kNoError;

const auto* FindRoutineControlStrategy()
{
    constexpr uint16_t kRoutineControlSid = 0x31u;
    const auto it = std::find_if(
        g_serviceStrategies.begin(),
        g_serviceStrategies.end(),
        [](const auto& s) { return s.serviceId == kRoutineControlSid; });
    return (it != g_serviceStrategies.end()) ? &(*it) : nullptr;
}

TEST(DiagDownloadRidTest, StrategyExistsForSid0x31)
{
    ASSERT_NE(FindRoutineControlStrategy(), nullptr);
}

TEST(DiagDownloadRidTest, KnownRidFF01PassesChecks)
{
    const auto* strategy = FindRoutineControlStrategy();
    ASSERT_NE(strategy, nullptr);

    CheckContext ctx{};
    ctx.currentSession = 0x02u;
    ctx.currentSecLevel = 0x02u;
    ctx.hasData = true;
    ctx.reqDataLen = 4;
    ctx.identifiedSubId = 0xFF01u;
    ctx.isFunctionalRequest = false;

    uint8_t dummyData[4] = {0x01, 0x00, 0x00, 0x00};
    ctx.reqDataPtr = dummyData;

    EXPECT_EQ(ExecuteChecks(*strategy, ctx), kNoError);
}

TEST(DiagDownloadRidTest, KnownRidDD02PassesInSession02)
{
    const auto* strategy = FindRoutineControlStrategy();
    ASSERT_NE(strategy, nullptr);

    CheckContext ctx{};
    ctx.currentSession = 0x02u;
    ctx.currentSecLevel = 0x02u;
    ctx.hasData = true;
    ctx.reqDataLen = 4;
    ctx.identifiedSubId = 0xDD02u;
    ctx.isFunctionalRequest = false;

    uint8_t dummyData[4] = {0x01, 0x00, 0x00, 0x00};
    ctx.reqDataPtr = dummyData;

    EXPECT_EQ(ExecuteChecks(*strategy, ctx), kNoError);
}

TEST(DiagDownloadRidTest, KnownRidDD03PassesInSession02)
{
    const auto* strategy = FindRoutineControlStrategy();
    ASSERT_NE(strategy, nullptr);

    CheckContext ctx{};
    ctx.currentSession = 0x02u;
    ctx.currentSecLevel = 0x02u;
    ctx.hasData = true;
    ctx.reqDataLen = 4;
    ctx.identifiedSubId = 0xDD03u;
    ctx.isFunctionalRequest = false;

    uint8_t dummyData[4] = {0x01, 0x00, 0x00, 0x00};
    ctx.reqDataPtr = dummyData;

    EXPECT_EQ(ExecuteChecks(*strategy, ctx), kNoError);
}

TEST(DiagDownloadRidTest, UnknownRidRejectsWithSubfunctionNotSupported)
{
    const auto* strategy = FindRoutineControlStrategy();
    ASSERT_NE(strategy, nullptr);

    CheckContext ctx{};
    ctx.currentSession = 0x02u;
    ctx.currentSecLevel = 0x02u;
    ctx.hasData = true;
    ctx.reqDataLen = 4;
    ctx.identifiedSubId = 0x9999u;
    ctx.isFunctionalRequest = false;

    uint8_t dummyData[4] = {0x01, 0x00, 0x00, 0x00};
    ctx.reqDataPtr = dummyData;

    EXPECT_EQ(ExecuteChecks(*strategy, ctx), UdsNrc::kSubfunctionNotSupported);
}

TEST(DiagDownloadRidTest, FunctionalRequestRejectsWithRequestOutOfRange)
{
    const auto* strategy = FindRoutineControlStrategy();
    ASSERT_NE(strategy, nullptr);

    CheckContext ctx{};
    ctx.currentSession = 0x02u;
    ctx.currentSecLevel = 0x02u;
    ctx.hasData = true;
    ctx.reqDataLen = 4;
    ctx.identifiedSubId = 0xFF01u;
    ctx.isFunctionalRequest = true;

    uint8_t dummyData[4] = {0x01, 0x00, 0x00, 0x00};
    ctx.reqDataPtr = dummyData;

    EXPECT_EQ(ExecuteChecks(*strategy, ctx), UdsNrc::kRequestOutOfRange);
}

TEST(DiagDownloadRidTest, DD02RejectsInSession01WithSecurityLevel0)
{
    const auto* strategy = FindRoutineControlStrategy();
    ASSERT_NE(strategy, nullptr);

    CheckContext ctx{};
    ctx.currentSession = 0x01u;
    ctx.currentSecLevel = 0x00u;
    ctx.hasData = true;
    ctx.reqDataLen = 4;
    ctx.identifiedSubId = 0xDD02u;
    ctx.isFunctionalRequest = false;

    uint8_t dummyData[4] = {0x01, 0x00, 0x00, 0x00};
    ctx.reqDataPtr = dummyData;

    EXPECT_EQ(ExecuteChecks(*strategy, ctx), UdsNrc::kServiceNotSupportedInActiveSession);
}

TEST(DiagDownloadRidTest, FF01AcceptsInAllAllowedSessions)
{
    const auto* strategy = FindRoutineControlStrategy();
    ASSERT_NE(strategy, nullptr);

    for (uint8_t session : {0x01u, 0x02u, 0x03u}) {
        CheckContext ctx{};
        ctx.currentSession = session;
        ctx.currentSecLevel = 0x02u;
        ctx.hasData = true;
        ctx.reqDataLen = 4;
        ctx.identifiedSubId = 0xFF01u;
        ctx.isFunctionalRequest = false;

        uint8_t dummyData[4] = {0x01, 0x00, 0x00, 0x00};
        ctx.reqDataPtr = dummyData;

        EXPECT_EQ(ExecuteChecks(*strategy, ctx), kNoError)
            << "Failed for session 0x" << std::hex << static_cast<int>(session);
    }
}

}  // namespace
