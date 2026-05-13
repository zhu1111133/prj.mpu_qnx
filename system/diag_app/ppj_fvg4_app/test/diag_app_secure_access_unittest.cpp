#include <gtest/gtest.h>

#include "diag_app_ipc.h"
#include "diag_app_secure_access.h"

#include <cstdint>
#include <string>
#include <vector>

using ara::diag::KeyCompareResultType;
using ara::diag::swc1::SecurityAccessAppl;
using diagapp::ARRAY_INDEX_0;
using diagapp::ARRAY_INDEX_1;
using diagapp::MAX_RESP_BUFFER_SIZE;
using diagapp::POS_RESP_SECURITY_ACCESS;
using diagapp::SEC_LEVEL1_SUBFUN_01;
using diagapp::SEC_LEVEL1_SUBFUN_02;
using diagapp::SID_SECURITY_ACCESS;

namespace {

enum class SecurityAccessIpcMode : std::uint8_t
{
    kGetSeedFailure = 0U,
    kGetSeedSuccess,
    kCompareValid,
    kCompareInvalid,
    kGetSeedWrongPositiveResponse,
    kCompareIpcFailWithPositiveResponse,
    kCompareWrongSidWithValidSubfunc
};

SecurityAccessIpcMode g_security_access_mode = SecurityAccessIpcMode::kGetSeedFailure;
std::vector<std::vector<std::uint8_t>> g_security_access_requests;

}  // namespace

namespace diagapp {

IpcResult ipc_request_response(const std::vector<std::uint8_t>& request_msg,
                               std::vector<std::uint8_t>& response_msg)
{
    g_security_access_requests.push_back(request_msg);
    response_msg.assign(MAX_RESP_BUFFER_SIZE, 0U);

    if (request_msg.size() >= 2U && request_msg[1] == SEC_LEVEL1_SUBFUN_01)
    {
        if (g_security_access_mode == SecurityAccessIpcMode::kGetSeedSuccess ||
            g_security_access_mode == SecurityAccessIpcMode::kCompareValid ||
            g_security_access_mode == SecurityAccessIpcMode::kCompareInvalid ||
            g_security_access_mode == SecurityAccessIpcMode::kCompareIpcFailWithPositiveResponse ||
            g_security_access_mode == SecurityAccessIpcMode::kCompareWrongSidWithValidSubfunc)
        {
            response_msg[ARRAY_INDEX_0] = POS_RESP_SECURITY_ACCESS;
            response_msg[2] = 0x12U;
            response_msg[3] = 0x34U;
            return IpcResult::Ok;
        }
        if (g_security_access_mode == SecurityAccessIpcMode::kGetSeedWrongPositiveResponse)
        {
            response_msg[ARRAY_INDEX_0] = 0x00U;
            response_msg[2] = 0x12U;
            response_msg[3] = 0x34U;
            return IpcResult::Ok;
        }

        response_msg[ARRAY_INDEX_0] = 0x00U;
        return IpcResult::NotOk;
    }

        if (request_msg.size() >= 4U && request_msg[1] == SEC_LEVEL1_SUBFUN_02)
    {
        if (g_security_access_mode == SecurityAccessIpcMode::kCompareValid)
        {
            response_msg[ARRAY_INDEX_0] = POS_RESP_SECURITY_ACCESS;
            response_msg[ARRAY_INDEX_1] = SEC_LEVEL1_SUBFUN_02;
            return IpcResult::Ok;
        }

        if (g_security_access_mode == SecurityAccessIpcMode::kCompareIpcFailWithPositiveResponse)
        {
            response_msg[ARRAY_INDEX_0] = POS_RESP_SECURITY_ACCESS;
            response_msg[ARRAY_INDEX_1] = SEC_LEVEL1_SUBFUN_02;
            return IpcResult::NotOk;
        }

        if (g_security_access_mode == SecurityAccessIpcMode::kCompareWrongSidWithValidSubfunc)
        {
            response_msg[ARRAY_INDEX_0] = 0x00U;
            response_msg[ARRAY_INDEX_1] = SEC_LEVEL1_SUBFUN_02;
            return IpcResult::Ok;
        }

        response_msg[ARRAY_INDEX_0] = POS_RESP_SECURITY_ACCESS;
        response_msg[ARRAY_INDEX_1] = 0x00U;
        return IpcResult::Ok;
    }

    return IpcResult::NotOk;
}

namespace {

class SecurityAccessApplTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        g_security_access_mode = SecurityAccessIpcMode::kGetSeedFailure;
        g_security_access_requests.clear();
    }

    ara::core::String rootCtx{"/test/context"};
    ara::diag::MetaInfo metaInfo{};
    ara::diag::CancellationHandler cancellationHandler{};
};

}  // namespace

TEST_F(SecurityAccessApplTest, EQ1A1_GetSeedBuildsRequestAndReturnsSeedOnSuccess)
{
    SecurityAccessAppl handler(rootCtx);
    g_security_access_mode = SecurityAccessIpcMode::kGetSeedSuccess;
    const std::vector<std::uint8_t> requestData{};

    auto future = handler.GetSeed(
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    const auto seedSpan = future.get();

    EXPECT_EQ(g_security_access_requests.size(), 1U);
    EXPECT_EQ(g_security_access_requests[0].size(), 2U);
    EXPECT_EQ(g_security_access_requests[0][0], SID_SECURITY_ACCESS);
    EXPECT_EQ(g_security_access_requests[0][1], SEC_LEVEL1_SUBFUN_01);
    EXPECT_EQ(seedSpan.size(), 2U);
    EXPECT_EQ(seedSpan[0], 0x12U);
    EXPECT_EQ(seedSpan[1], 0x34U);
}

TEST_F(SecurityAccessApplTest, EQ1A1_GetSeedTakesErrorPathWhenIpcFails)
{
    SecurityAccessAppl handler(rootCtx);
    g_security_access_mode = SecurityAccessIpcMode::kGetSeedFailure;
    const std::vector<std::uint8_t> requestData{};

    auto future = handler.GetSeed(
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)future;

    EXPECT_EQ(g_security_access_requests.size(), 1U);
    EXPECT_EQ(g_security_access_requests[0].size(), 2U);
    EXPECT_EQ(g_security_access_requests[0][0], SID_SECURITY_ACCESS);
    EXPECT_EQ(g_security_access_requests[0][1], SEC_LEVEL1_SUBFUN_01);
}

TEST_F(SecurityAccessApplTest, EQ1A1_CompareKeyRejectsWrongSequence)
{
    SecurityAccessAppl handler(rootCtx);
    const std::vector<std::uint8_t> key{0x12U, 0x34U};

    testing::internal::CaptureStdout();
    auto future = handler.CompareKey(
        ara::core::Span<const std::uint8_t>(key),
        metaInfo,
        cancellationHandler);
    (void)future;
    const std::string stdoutText = testing::internal::GetCapturedStdout();

    EXPECT_EQ(g_security_access_requests.size(), 0U);
    EXPECT_EQ(stdoutText.find("wrong sequence") != std::string::npos, true);
}

TEST_F(SecurityAccessApplTest, EQ1A1_CompareKeyReturnsValidAndResetsSequence)
{
    SecurityAccessAppl handler(rootCtx);
    g_security_access_mode = SecurityAccessIpcMode::kCompareValid;
    const std::vector<std::uint8_t> requestData{};
    const std::vector<std::uint8_t> key{0xABU, 0xCDU};

    auto seedFuture = handler.GetSeed(
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)seedFuture;

    auto compareFuture = handler.CompareKey(
        ara::core::Span<const std::uint8_t>(key),
        metaInfo,
        cancellationHandler);

    EXPECT_EQ(compareFuture.get(), KeyCompareResultType::kKeyValid);
    EXPECT_EQ(g_security_access_requests.size(), 2U);
    EXPECT_EQ(g_security_access_requests[1].size(), 4U);
    EXPECT_EQ(g_security_access_requests[1][0], SID_SECURITY_ACCESS);
    EXPECT_EQ(g_security_access_requests[1][1], SEC_LEVEL1_SUBFUN_02);
    EXPECT_EQ(g_security_access_requests[1][2], 0xABU);
    EXPECT_EQ(g_security_access_requests[1][3], 0xCDU);

    testing::internal::CaptureStdout();
    auto secondCompareFuture = handler.CompareKey(
        ara::core::Span<const std::uint8_t>(key),
        metaInfo,
        cancellationHandler);
    (void)secondCompareFuture;
    const std::string stdoutText = testing::internal::GetCapturedStdout();

    EXPECT_EQ(g_security_access_requests.size(), 2U);
    EXPECT_EQ(stdoutText.find("wrong sequence") != std::string::npos, true);
}

TEST_F(SecurityAccessApplTest, EQ1A1_CompareKeyReturnsInvalidWhenResponseDoesNotUnlock)
{
    SecurityAccessAppl handler(rootCtx);
    g_security_access_mode = SecurityAccessIpcMode::kCompareInvalid;
    const std::vector<std::uint8_t> requestData{};
    const std::vector<std::uint8_t> key{0x55U, 0x66U};

    auto seedFuture = handler.GetSeed(
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)seedFuture;

    auto compareFuture = handler.CompareKey(
        ara::core::Span<const std::uint8_t>(key),
        metaInfo,
        cancellationHandler);

    EXPECT_EQ(compareFuture.get(), KeyCompareResultType::kKeyInvalid);
    EXPECT_EQ(g_security_access_requests.size(), 2U);
    EXPECT_EQ(g_security_access_requests[1].size(), 4U);
    EXPECT_EQ(g_security_access_requests[1][0], SID_SECURITY_ACCESS);
    EXPECT_EQ(g_security_access_requests[1][1], SEC_LEVEL1_SUBFUN_02);
    EXPECT_EQ(g_security_access_requests[1][2], 0x55U);
    EXPECT_EQ(g_security_access_requests[1][3], 0x66U);
}

TEST_F(SecurityAccessApplTest, EQ1A1_GetSeedTakesErrorPathWhenIpcIsOkButPositiveSidIsMissing)
{
    SecurityAccessAppl handler(rootCtx);
    g_security_access_mode = SecurityAccessIpcMode::kGetSeedWrongPositiveResponse;
    const std::vector<std::uint8_t> requestData{};

    auto future = handler.GetSeed(
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)future;

    EXPECT_EQ(g_security_access_requests.size(), 1U);
    EXPECT_EQ(g_security_access_requests[0].size(), 2U);
    EXPECT_EQ(g_security_access_requests[0][0], SID_SECURITY_ACCESS);
    EXPECT_EQ(g_security_access_requests[0][1], SEC_LEVEL1_SUBFUN_01);
}

TEST_F(SecurityAccessApplTest, EQ1A1_CompareKeyReturnsInvalidWhenIpcFailsEvenWithPositivePayload)
{
    SecurityAccessAppl handler(rootCtx);
    g_security_access_mode = SecurityAccessIpcMode::kCompareIpcFailWithPositiveResponse;
    const std::vector<std::uint8_t> requestData{};
    const std::vector<std::uint8_t> key{0x21U, 0x43U};

    auto seedFuture = handler.GetSeed(
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)seedFuture;

    auto compareFuture = handler.CompareKey(
        ara::core::Span<const std::uint8_t>(key),
        metaInfo,
        cancellationHandler);

    EXPECT_EQ(compareFuture.get(), KeyCompareResultType::kKeyInvalid);
    EXPECT_EQ(g_security_access_requests.size(), 2U);
    EXPECT_EQ(g_security_access_requests[1][0], SID_SECURITY_ACCESS);
    EXPECT_EQ(g_security_access_requests[1][1], SEC_LEVEL1_SUBFUN_02);
    EXPECT_EQ(g_security_access_requests[1][2], 0x21U);
    EXPECT_EQ(g_security_access_requests[1][3], 0x43U);
}

TEST_F(SecurityAccessApplTest, EQ1A1_CompareKeyReturnsInvalidWhenSidIsWrongButSubfunctionMatches)
{
    SecurityAccessAppl handler(rootCtx);
    g_security_access_mode = SecurityAccessIpcMode::kCompareWrongSidWithValidSubfunc;
    const std::vector<std::uint8_t> requestData{};
    const std::vector<std::uint8_t> key{0x65U, 0x87U};

    auto seedFuture = handler.GetSeed(
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)seedFuture;

    auto compareFuture = handler.CompareKey(
        ara::core::Span<const std::uint8_t>(key),
        metaInfo,
        cancellationHandler);

    EXPECT_EQ(compareFuture.get(), KeyCompareResultType::kKeyInvalid);
    EXPECT_EQ(g_security_access_requests.size(), 2U);
    EXPECT_EQ(g_security_access_requests[1][0], SID_SECURITY_ACCESS);
    EXPECT_EQ(g_security_access_requests[1][1], SEC_LEVEL1_SUBFUN_02);
    EXPECT_EQ(g_security_access_requests[1][2], 0x65U);
    EXPECT_EQ(g_security_access_requests[1][3], 0x87U);
}

}  // namespace diagapp