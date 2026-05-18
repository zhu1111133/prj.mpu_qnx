#include <algorithm>

#include "gtest/gtest.h"
#include "serviceconditiontypes.hpp"

namespace {

using bosch::bsw::otaclient::checker::CheckContext;
using bosch::bsw::otaclient::checker::CheckFunction;
using bosch::bsw::otaclient::checker::ExecuteChecks;
using bosch::bsw::otaclient::checker::MakeDataLengthCheck;
using bosch::bsw::otaclient::checker::MakeProgStateCheck;
using bosch::bsw::otaclient::checker::MakeSecurityCheck;
using bosch::bsw::otaclient::checker::MakeSessionCheck;
using bosch::bsw::otaclient::checker::ServiceCheckStrategy;
using bosch::bsw::otaclient::checker::TransferDirection;
using bosch::bsw::otaclient::checker::UdsNrc;
using bosch::bsw::otaclient::checker::g_serviceStrategies;
using bosch::bsw::otaclient::checker::kNoError;

const ServiceCheckStrategy* FindStrategyBySid(const std::uint16_t sid)
{
    const auto it = std::find_if(
        g_serviceStrategies.begin(),
        g_serviceStrategies.end(),
        [sid](const auto& strategy) { return strategy.serviceId == sid; });

    if (it == g_serviceStrategies.end()) {
        return nullptr;
    }

    return &(*it);
}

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

TEST(ServiceConditionCheckTest, SessionCheckPassesWhenRuleIsEmpty)
{
    auto check = MakeSessionCheck({});
    CheckContext ctx{};
    ctx.currentSession = 0xFFu;

    EXPECT_EQ(check(ctx), kNoError);
}

TEST(ServiceConditionCheckTest, SecurityCheckRejectsLowerLevel)
{
    auto check = MakeSecurityCheck(0x02u);
    CheckContext ctx{};
    ctx.currentSecLevel = 0x01u;

    EXPECT_EQ(check(ctx), UdsNrc::kSecurityAccessDenied);
}

TEST(ServiceConditionCheckTest, SecurityCheckPassesWhenLevelIsSufficient)
{
    auto check = MakeSecurityCheck(0x02u);
    CheckContext ctx{};
    ctx.currentSecLevel = 0x02u;

    EXPECT_EQ(check(ctx), kNoError);
}

TEST(ServiceConditionCheckTest, DataLengthCheckAcceptsRange)
{
    auto check = MakeDataLengthCheck(2u, 4u);
    CheckContext ctx{};
    ctx.reqDataLen = 3u;

    EXPECT_EQ(check(ctx), kNoError);
}

TEST(ServiceConditionCheckTest, DataLengthCheckRejectsOutOfRange)
{
    auto check = MakeDataLengthCheck(2u, 4u);
    CheckContext ctx{};
    ctx.reqDataLen = 1u;

    EXPECT_EQ(check(ctx), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);
}

TEST(ServiceConditionCheckTest, ProgramStateCheckRejectsDisallowedMask)
{
    auto check = MakeProgStateCheck(0x02u);
    CheckContext ctx{};
    ctx.progStateMask = 0x01u;

    EXPECT_EQ(check(ctx), UdsNrc::kConditionsNotCorrect);
}

TEST(ServiceConditionCheckTest, ProgramStateCheckPassesWithWildcardMask)
{
    auto check = MakeProgStateCheck(0xFFFFFFFFu);
    CheckContext ctx{};
    ctx.progStateMask = 0u;

    EXPECT_EQ(check(ctx), kNoError);
}

TEST(ServiceConditionCheckTest, ProgramStateCheckPassesWhenMaskIntersects)
{
    auto check = MakeProgStateCheck(0x02u);
    CheckContext ctx{};
    ctx.progStateMask = 0x02u;

    EXPECT_EQ(check(ctx), kNoError);
}

TEST(ServiceConditionCheckTest, ExecuteChecksReturnsEarlyOnGlobalFailure)
{
    ServiceCheckStrategy strategy{};
    strategy.serviceId = 0x31u;
    strategy.globalChecks = {
        [](const CheckContext&) { return UdsNrc::kSecurityAccessDenied; },
    };
    strategy.defaultSubFunctionRule = {
        [](const CheckContext&) { return kNoError; },
    };

    CheckContext ctx{};
    ctx.identifiedSubId = 0x0001u;

    EXPECT_EQ(ExecuteChecks(strategy, ctx), UdsNrc::kSecurityAccessDenied);
}

TEST(ServiceConditionCheckTest, ExecuteChecksUsesSpecificRulesAndReturnsNoError)
{
    ServiceCheckStrategy strategy{};
    strategy.serviceId = 0x31u;
    strategy.globalChecks = {
        [](const CheckContext&) { return kNoError; },
    };
    strategy.subFunctionRules[0x0006u] = {
        [](const CheckContext&) { return kNoError; },
    };
    strategy.defaultSubFunctionRule = {
        [](const CheckContext&) { return UdsNrc::kRequestOutOfRange; },
    };

    CheckContext ctx{};
    ctx.identifiedSubId = 0x0006u;

    EXPECT_EQ(ExecuteChecks(strategy, ctx), kNoError);
}

TEST(ServiceConditionCheckTest, ExecuteChecksParsesSubIdForSid38)
{
    ServiceCheckStrategy strategy{};
    strategy.serviceId = 0x38u;
    strategy.globalChecks = {
        [](const CheckContext&) { return kNoError; },
    };
    strategy.subFunctionRules[0x0006u] = {
        [](const CheckContext&) { return kNoError; },
    };
    strategy.defaultSubFunctionRule = {
        [](const CheckContext&) { return UdsNrc::kSubfunctionNotSupported; },
    };

    const std::uint8_t data[] = {0x86u};
    CheckContext ctx{};
    ctx.hasData = true;
    ctx.reqDataLen = 1u;
    ctx.reqDataPtr = data;
    ctx.identifiedSubId = 0u;

    EXPECT_EQ(ExecuteChecks(strategy, ctx), kNoError);
    EXPECT_EQ(ctx.identifiedSubId, 0x0006u);
}

TEST(ServiceConditionCheckTest, ExecuteChecksParsesZeroSubIdWhenNoData)
{
    ServiceCheckStrategy strategy{};
    strategy.serviceId = 0x38u;
    strategy.globalChecks = {
        [](const CheckContext&) { return kNoError; },
    };
    strategy.defaultSubFunctionRule = {
        [](const CheckContext&) { return kNoError; },
    };

    CheckContext ctx{};
    ctx.hasData = false;
    ctx.reqDataLen = 0u;
    ctx.reqDataPtr = nullptr;
    ctx.identifiedSubId = 0u;

    EXPECT_EQ(ExecuteChecks(strategy, ctx), kNoError);
    EXPECT_EQ(ctx.identifiedSubId, 0u);
}

TEST(ServiceConditionCheckTest, ExecuteChecksParsesZeroSubIdWhenLengthIsZero)
{
    ServiceCheckStrategy strategy{};
    strategy.serviceId = 0x38u;
    strategy.globalChecks = {
        [](const CheckContext&) { return kNoError; },
    };
    strategy.defaultSubFunctionRule = {
        [](const CheckContext&) { return kNoError; },
    };

    const std::uint8_t data[] = {0x01u};
    CheckContext ctx{};
    ctx.hasData = true;
    ctx.reqDataLen = 0u;
    ctx.reqDataPtr = data;
    ctx.identifiedSubId = 0u;

    EXPECT_EQ(ExecuteChecks(strategy, ctx), kNoError);
    EXPECT_EQ(ctx.identifiedSubId, 0u);
}

TEST(ServiceConditionCheckTest, ExecuteChecksRejectsUnknownDidForReadByIdentifier)
{
    const auto* strategy = FindStrategyBySid(0x22u);
    ASSERT_NE(strategy, nullptr);

    CheckContext ctx{};
    ctx.hasData = false;
    ctx.reqDataLen = 0u;
    ctx.reqDataPtr = nullptr;
    ctx.identifiedSubId = 0xABCDu;

    EXPECT_EQ(ExecuteChecks(*strategy, ctx), UdsNrc::kRequestOutOfRange);
}

TEST(ServiceConditionCheckTest, RoutineControlRejectsFunctionalRequest)
{
    const auto* strategy = FindStrategyBySid(0x31u);
    ASSERT_NE(strategy, nullptr);

    CheckContext ctx{};
    ctx.reqDataLen = 0u;
    ctx.isFunctionalRequest = true;
    ctx.identifiedSubId = 0xFF01u;

    EXPECT_EQ(ExecuteChecks(*strategy, ctx), UdsNrc::kRequestOutOfRange);
}

TEST(ServiceConditionCheckTest, RoutineControlAcceptsKnownRid)
{
    const auto* strategy = FindStrategyBySid(0x31u);
    ASSERT_NE(strategy, nullptr);

    CheckContext ctx{};
    ctx.reqDataLen = 0u;
    ctx.isFunctionalRequest = false;
    ctx.currentSession = 0x02u;
    ctx.currentSecLevel = 0x02u;
    ctx.identifiedSubId = 0xDD02u;

    EXPECT_EQ(ExecuteChecks(*strategy, ctx), kNoError);
}

TEST(ServiceConditionCheckTest, RoutineControlRejectsUnknownRid)
{
    const auto* strategy = FindStrategyBySid(0x31u);
    ASSERT_NE(strategy, nullptr);

    CheckContext ctx{};
    ctx.reqDataLen = 0u;
    ctx.isFunctionalRequest = false;
    ctx.identifiedSubId = 0x2222u;

    EXPECT_EQ(ExecuteChecks(*strategy, ctx), UdsNrc::kRequestOutOfRange);
}

TEST(ServiceConditionCheckTest, ReadDataByIdentifierCoversKnownDidAndFailures)
{
    const auto* strategy = FindStrategyBySid(0x22u);
    ASSERT_NE(strategy, nullptr);

    CheckContext success{};
    success.hasData = false;
    success.reqDataLen = 0u;
    success.reqDataPtr = nullptr;
    success.currentSession = 0x01u;
    success.currentSecLevel = 0x00u;
    success.identifiedSubId = 0x198Du;
    EXPECT_EQ(ExecuteChecks(*strategy, success), kNoError);

    CheckContext sessionFail{};
    sessionFail.hasData = false;
    sessionFail.reqDataLen = 0u;
    sessionFail.reqDataPtr = nullptr;
    sessionFail.currentSession = 0x01u;
    sessionFail.currentSecLevel = 0x02u;
    sessionFail.identifiedSubId = 0xF184u;
    EXPECT_EQ(ExecuteChecks(*strategy, sessionFail), UdsNrc::kServiceNotSupportedInActiveSession);

    CheckContext securityFail{};
    securityFail.hasData = false;
    securityFail.reqDataLen = 0u;
    securityFail.reqDataPtr = nullptr;
    securityFail.currentSession = 0x02u;
    securityFail.currentSecLevel = 0x00u;
    securityFail.identifiedSubId = 0xF184u;
    EXPECT_EQ(ExecuteChecks(*strategy, securityFail), UdsNrc::kSecurityAccessDenied);

    CheckContext lengthFail{};
    lengthFail.reqDataLen = 1u;
    lengthFail.identifiedSubId = 0x198Du;
    EXPECT_EQ(ExecuteChecks(*strategy, lengthFail), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);
}

TEST(ServiceConditionCheckTest, WriteDataByIdentifierCoversSuccessAndFailures)
{
    const auto* strategy = FindStrategyBySid(0x2Eu);
    ASSERT_NE(strategy, nullptr);

    CheckContext lengthFail{};
    lengthFail.reqDataLen = 2u;
    lengthFail.identifiedSubId = 0xF184u;
    EXPECT_EQ(ExecuteChecks(*strategy, lengthFail), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    CheckContext securityFail{};
    securityFail.reqDataLen = 3u;
    securityFail.currentSession = 0x02u;
    securityFail.currentSecLevel = 0x01u;
    securityFail.identifiedSubId = 0xF184u;
    EXPECT_EQ(ExecuteChecks(*strategy, securityFail), UdsNrc::kSecurityAccessDenied);

    CheckContext success{};
    success.reqDataLen = 3u;
    success.currentSession = 0x02u;
    success.currentSecLevel = 0x02u;
    success.identifiedSubId = 0xF184u;
    EXPECT_EQ(ExecuteChecks(*strategy, success), kNoError);

    CheckContext unknownDid{};
    unknownDid.reqDataLen = 3u;
    unknownDid.identifiedSubId = 0x1001u;
    EXPECT_EQ(ExecuteChecks(*strategy, unknownDid), UdsNrc::kRequestOutOfRange);
}

TEST(ServiceConditionCheckTest, RequestDownloadBusinessChecks)
{
    const auto* strategy = FindStrategyBySid(0x34u);
    ASSERT_NE(strategy, nullptr);

    const std::uint8_t invalidFmt[] = {0x00u, 0x40u, 0u, 0u};
    CheckContext invalidFmtCtx{};
    invalidFmtCtx.hasData = true;
    invalidFmtCtx.reqDataLen = 4u;
    invalidFmtCtx.reqDataPtr = invalidFmt;
    invalidFmtCtx.currentSession = 0x02u;
    invalidFmtCtx.currentSecLevel = 0x02u;
    EXPECT_EQ(ExecuteChecks(*strategy, invalidFmtCtx), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    const std::uint8_t shortPayload[] = {0x00u, 0x44u, 0x00u, 0x14u, 0x00u, 0x00u, 0x00u, 0x01u, 0x00u};
    CheckContext shortCtx{};
    shortCtx.hasData = true;
    shortCtx.reqDataLen = sizeof(shortPayload);
    shortCtx.reqDataPtr = shortPayload;
    shortCtx.currentSession = 0x02u;
    shortCtx.currentSecLevel = 0x02u;
    EXPECT_EQ(ExecuteChecks(*strategy, shortCtx), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    const std::uint8_t zeroSize[] = {0x00u, 0x44u, 0x00u, 0x14u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u};
    CheckContext zeroSizeCtx{};
    zeroSizeCtx.hasData = true;
    zeroSizeCtx.reqDataLen = sizeof(zeroSize);
    zeroSizeCtx.reqDataPtr = zeroSize;
    zeroSizeCtx.currentSession = 0x02u;
    zeroSizeCtx.currentSecLevel = 0x02u;
    EXPECT_EQ(ExecuteChecks(*strategy, zeroSizeCtx), UdsNrc::kRequestOutOfRange);

    const std::uint8_t tooLarge[] = {0x00u, 0x44u, 0x00u, 0x14u, 0x00u, 0x20u, 0x00u, 0x00u, 0x00u, 0x01u};
    CheckContext tooLargeCtx{};
    tooLargeCtx.hasData = true;
    tooLargeCtx.reqDataLen = sizeof(tooLarge);
    tooLargeCtx.reqDataPtr = tooLarge;
    tooLargeCtx.currentSession = 0x02u;
    tooLargeCtx.currentSecLevel = 0x02u;
    EXPECT_EQ(ExecuteChecks(*strategy, tooLargeCtx), UdsNrc::kRequestOutOfRange);

    const std::uint8_t wrongAddr[] = {0x00u, 0x44u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x01u};
    CheckContext wrongAddrCtx{};
    wrongAddrCtx.hasData = true;
    wrongAddrCtx.reqDataLen = sizeof(wrongAddr);
    wrongAddrCtx.reqDataPtr = wrongAddr;
    wrongAddrCtx.currentSession = 0x02u;
    wrongAddrCtx.currentSecLevel = 0x02u;
    EXPECT_EQ(ExecuteChecks(*strategy, wrongAddrCtx), UdsNrc::kRequestOutOfRange);

    const std::uint8_t ok[] = {0x00u, 0x44u, 0x00u, 0x14u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x01u};
    CheckContext okCtx{};
    okCtx.hasData = true;
    okCtx.reqDataLen = sizeof(ok);
    okCtx.reqDataPtr = ok;
    okCtx.currentSession = 0x02u;
    okCtx.currentSecLevel = 0x02u;
    EXPECT_EQ(ExecuteChecks(*strategy, okCtx), kNoError);

    CheckContext noDataCtx{};
    noDataCtx.hasData = false;
    noDataCtx.reqDataLen = 4u;
    noDataCtx.reqDataPtr = ok;
    noDataCtx.currentSession = 0x02u;
    noDataCtx.currentSecLevel = 0x02u;
    EXPECT_EQ(ExecuteChecks(*strategy, noDataCtx), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);
}

TEST(ServiceConditionCheckTest, TransferAndExitDownloadChecks)
{
    const auto* transfer = FindStrategyBySid(0x36u);
    const auto* exitDownload = FindStrategyBySid(0x37u);
    ASSERT_NE(transfer, nullptr);
    ASSERT_NE(exitDownload, nullptr);

    const std::uint8_t transferOnlyCounter[] = {0x01u};
    const std::uint8_t transferWithPayload[] = {0x01u, 0xAAu};

    CheckContext transferLenFail{};
    transferLenFail.hasData = true;
    transferLenFail.reqDataLen = 1u;
    transferLenFail.reqDataPtr = transferOnlyCounter;
    transferLenFail.transferDirection = TransferDirection::Download;
    EXPECT_EQ(ExecuteChecks(*transfer, transferLenFail), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    CheckContext transferSessionFail{};
    transferSessionFail.hasData = true;
    transferSessionFail.reqDataLen = 2u;
    transferSessionFail.reqDataPtr = transferWithPayload;
    transferSessionFail.transferDirection = TransferDirection::Download;
    transferSessionFail.currentSession = 0x01u;
    transferSessionFail.currentSecLevel = 0x02u;
    EXPECT_EQ(ExecuteChecks(*transfer, transferSessionFail), UdsNrc::kServiceNotSupportedInActiveSession);

    CheckContext transferSecurityFail{};
    transferSecurityFail.hasData = true;
    transferSecurityFail.reqDataLen = 2u;
    transferSecurityFail.reqDataPtr = transferWithPayload;
    transferSecurityFail.transferDirection = TransferDirection::Download;
    transferSecurityFail.currentSession = 0x02u;
    transferSecurityFail.currentSecLevel = 0x01u;
    EXPECT_EQ(ExecuteChecks(*transfer, transferSecurityFail), UdsNrc::kSecurityAccessDenied);

    CheckContext transferOk{};
    transferOk.hasData = true;
    transferOk.reqDataLen = 2u;
    transferOk.reqDataPtr = transferWithPayload;
    transferOk.transferDirection = TransferDirection::Download;
    transferOk.currentSession = 0x02u;
    transferOk.currentSecLevel = 0x02u;
    EXPECT_EQ(ExecuteChecks(*transfer, transferOk), kNoError);

    CheckContext exitLenFail{};
    exitLenFail.reqDataLen = 1u;
    EXPECT_EQ(ExecuteChecks(*exitDownload, exitLenFail), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    CheckContext exitOk{};
    exitOk.reqDataLen = 0u;
    exitOk.currentSession = 0x02u;
    exitOk.currentSecLevel = 0x02u;
    EXPECT_EQ(ExecuteChecks(*exitDownload, exitOk), kNoError);
}

TEST(ServiceConditionCheckTest, RequestTransferFileWriteModeLogicCoverage)
{
    const auto* strategy = FindStrategyBySid(0x38u);
    ASSERT_NE(strategy, nullptr);

    const auto write01 = strategy->subFunctionRules.find(0x01u);
    ASSERT_NE(write01, strategy->subFunctionRules.end());
    ASSERT_GE(write01->second.size(), 4u);
    const CheckFunction& writeLogic = write01->second[3];

    CheckContext tooShortDirect{};
    tooShortDirect.hasData = true;
    tooShortDirect.reqDataLen = 2u;
    const std::uint8_t tiny[] = {0x01u, 0x00u};
    tooShortDirect.reqDataPtr = tiny;
    EXPECT_EQ(writeLogic(tooShortDirect), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    const std::uint8_t fplZero[] = {0x01u, 0x00u, 0x00u, 0x00u, 0x01u, 0x01u};
    CheckContext fplZeroCtx{};
    fplZeroCtx.hasData = true;
    fplZeroCtx.reqDataLen = sizeof(fplZero);
    fplZeroCtx.reqDataPtr = fplZero;
    EXPECT_EQ(writeLogic(fplZeroCtx), UdsNrc::kRequestOutOfRange);

    const std::uint8_t missingDfi[] = {0x01u, 0x00u, 0x03u, 'a', 'b', 'c'};
    CheckContext missingDfiCtx{};
    missingDfiCtx.hasData = true;
    missingDfiCtx.reqDataLen = sizeof(missingDfi);
    missingDfiCtx.reqDataPtr = missingDfi;
    EXPECT_EQ(writeLogic(missingDfiCtx), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    const std::uint8_t missingFsl[] = {0x01u, 0x00u, 0x01u, 'a', 0x00u};
    CheckContext missingFslCtx{};
    missingFslCtx.hasData = true;
    missingFslCtx.reqDataLen = sizeof(missingFsl);
    missingFslCtx.reqDataPtr = missingFsl;
    EXPECT_EQ(writeLogic(missingFslCtx), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    const std::uint8_t fslZero[] = {0x01u, 0x00u, 0x01u, 'a', 0x00u, 0x00u};
    CheckContext fslZeroCtx{};
    fslZeroCtx.hasData = true;
    fslZeroCtx.reqDataLen = sizeof(fslZero);
    fslZeroCtx.reqDataPtr = fslZero;
    EXPECT_EQ(writeLogic(fslZeroCtx), UdsNrc::kRequestOutOfRange);

    const std::uint8_t shortForFileSizes[] = {0x01u, 0x00u, 0x01u, 'a', 0x00u, 0x02u, 0x00u};
    CheckContext shortForFileSizesCtx{};
    shortForFileSizesCtx.hasData = true;
    shortForFileSizesCtx.reqDataLen = sizeof(shortForFileSizes);
    shortForFileSizesCtx.reqDataPtr = shortForFileSizes;
    EXPECT_EQ(writeLogic(shortForFileSizesCtx), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    const std::uint8_t fsucZero[] = {0x01u, 0x00u, 0x01u, 'a', 0x00u, 0x01u, 0x00u, 0x01u};
    CheckContext fsucZeroCtx{};
    fsucZeroCtx.hasData = true;
    fsucZeroCtx.reqDataLen = sizeof(fsucZero);
    fsucZeroCtx.reqDataPtr = fsucZero;
    EXPECT_EQ(writeLogic(fsucZeroCtx), UdsNrc::kRequestOutOfRange);

    const std::uint8_t fsucTooLarge[] = {
        0x01u, 0x00u, 0x01u, 'a', 0x00u, 0x04u,
        0x20u, 0x00u, 0x00u, 0x01u,
        0x00u, 0x00u, 0x00u, 0x01u};
    CheckContext fsucTooLargeCtx{};
    fsucTooLargeCtx.hasData = true;
    fsucTooLargeCtx.reqDataLen = sizeof(fsucTooLarge);
    fsucTooLargeCtx.reqDataPtr = fsucTooLarge;
    EXPECT_EQ(writeLogic(fsucTooLargeCtx), UdsNrc::kRequestOutOfRange);

    const std::uint8_t writeOk[] = {
        0x01u, 0x00u, 0x01u, 'a', 0x00u, 0x01u,
        0x01u, 0x01u};
    CheckContext writeOkCtx{};
    writeOkCtx.hasData = true;
    writeOkCtx.reqDataLen = sizeof(writeOk);
    writeOkCtx.reqDataPtr = writeOk;
    EXPECT_EQ(writeLogic(writeOkCtx), kNoError);
}

TEST(ServiceConditionCheckTest, RequestTransferFileReadModeAndExecutePaths)
{
    const auto* strategy = FindStrategyBySid(0x38u);
    ASSERT_NE(strategy, nullptr);

    CheckContext globalLenFail{};
    globalLenFail.reqDataLen = 0u;
    EXPECT_EQ(ExecuteChecks(*strategy, globalLenFail), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    const std::uint8_t unsupportedMode[] = {0x7Fu};
    CheckContext unsupportedCtx{};
    unsupportedCtx.hasData = true;
    unsupportedCtx.reqDataLen = sizeof(unsupportedMode);
    unsupportedCtx.reqDataPtr = unsupportedMode;
    unsupportedCtx.identifiedSubId = 0u;
    EXPECT_EQ(ExecuteChecks(*strategy, unsupportedCtx), UdsNrc::kSubfunctionNotSupported);

    const auto read04 = strategy->subFunctionRules.find(0x04u);
    ASSERT_NE(read04, strategy->subFunctionRules.end());
    ASSERT_GE(read04->second.size(), 4u);
    const CheckFunction& readLogic = read04->second[3];

    CheckContext readTooShort{};
    readTooShort.hasData = true;
    readTooShort.reqDataLen = 2u;
    const std::uint8_t shortBuf[] = {0x04u, 0x00u};
    readTooShort.reqDataPtr = shortBuf;
    EXPECT_EQ(readLogic(readTooShort), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    const std::uint8_t readFplZero[] = {0x04u, 0x00u, 0x00u};
    CheckContext readFplZeroCtx{};
    readFplZeroCtx.hasData = true;
    readFplZeroCtx.reqDataLen = sizeof(readFplZero);
    readFplZeroCtx.reqDataPtr = readFplZero;
    EXPECT_EQ(readLogic(readFplZeroCtx), UdsNrc::kRequestOutOfRange);

    const std::uint8_t readLenMismatch[] = {0x04u, 0x00u, 0x01u, 'a', 0x00u, 0x00u};
    CheckContext readLenMismatchCtx{};
    readLenMismatchCtx.hasData = true;
    readLenMismatchCtx.reqDataLen = sizeof(readLenMismatch);
    readLenMismatchCtx.reqDataPtr = readLenMismatch;
    EXPECT_EQ(readLogic(readLenMismatchCtx), UdsNrc::kIncorrectMessageLengthOrInvalidFormat);

    const std::uint8_t readOk[] = {0x04u, 0x00u, 0x01u, 'a', 0x00u};
    CheckContext readOkCtx{};
    readOkCtx.hasData = true;
    readOkCtx.reqDataLen = sizeof(readOk);
    readOkCtx.reqDataPtr = readOk;
    EXPECT_EQ(readLogic(readOkCtx), kNoError);

    CheckContext readExecuteSessionFail{};
    readExecuteSessionFail.hasData = true;
    readExecuteSessionFail.reqDataLen = sizeof(readOk);
    readExecuteSessionFail.reqDataPtr = readOk;
    readExecuteSessionFail.currentSession = 0x01u;
    readExecuteSessionFail.currentSecLevel = 0x02u;
    readExecuteSessionFail.identifiedSubId = 0u;
    EXPECT_EQ(ExecuteChecks(*strategy, readExecuteSessionFail), UdsNrc::kServiceNotSupportedInActiveSession);

    CheckContext readExecuteSecurityFail{};
    readExecuteSecurityFail.hasData = true;
    readExecuteSecurityFail.reqDataLen = sizeof(readOk);
    readExecuteSecurityFail.reqDataPtr = readOk;
    readExecuteSecurityFail.currentSession = 0x02u;
    readExecuteSecurityFail.currentSecLevel = 0x01u;
    readExecuteSecurityFail.identifiedSubId = 0u;
    EXPECT_EQ(ExecuteChecks(*strategy, readExecuteSecurityFail), UdsNrc::kSecurityAccessDenied);

    CheckContext readExecuteOk{};
    readExecuteOk.hasData = true;
    readExecuteOk.reqDataLen = sizeof(readOk);
    readExecuteOk.reqDataPtr = readOk;
    readExecuteOk.currentSession = 0x02u;
    readExecuteOk.currentSecLevel = 0x02u;
    readExecuteOk.identifiedSubId = 0u;
    EXPECT_EQ(ExecuteChecks(*strategy, readExecuteOk), kNoError);
}

}  // namespace