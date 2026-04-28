#include <gtest/gtest.h>

#include "0x14/diag_app_cleardtc.h"
#include "diag_app_ipc.h"

#include <cstdint>
#include <string>
#include <vector>

using diagapp::MAX_RESP_BUFFER_SIZE;
using diagapp::NRC_78;
using diagapp::POS_RESP_CLEAR_DTC;
using diagapp::SID_CLEAR_DTC;

namespace {

enum class ClearDtcIpcMode : std::uint8_t
{
    kFail = 0U,
    kWrongFirstResponse,
    kPendingThenPositive
};

ClearDtcIpcMode g_clear_dtc_mode = ClearDtcIpcMode::kFail;
std::vector<std::vector<std::uint8_t>> g_clear_dtc_requests;
std::uint8_t g_clear_dtc_txid = 0U;

}  // namespace

namespace diagapp {

IpcResult ipc_request_response(const std::vector<std::uint8_t>& request_msg,
                               std::vector<std::uint8_t>& response_msg)
{
    g_clear_dtc_requests.push_back(request_msg);
    response_msg.assign(MAX_RESP_BUFFER_SIZE, 0U);

    switch (g_clear_dtc_mode)
    {
        case ClearDtcIpcMode::kFail:
            return IpcResult::NotOk;

        case ClearDtcIpcMode::kWrongFirstResponse:
            response_msg[0] = POS_RESP_CLEAR_DTC;
            return IpcResult::Ok;

        case ClearDtcIpcMode::kPendingThenPositive:
            if (g_clear_dtc_requests.size() == 1U)
            {
                g_clear_dtc_txid = 0x5AU;
                response_msg[0] = NRC_78;
                response_msg[1] = g_clear_dtc_txid;
                return IpcResult::Ok;
            }

            if (g_clear_dtc_requests.size() == 2U)
            {
                response_msg[0] = NRC_78;
                return IpcResult::Ok;
            }

            response_msg[0] = POS_RESP_CLEAR_DTC;
            return IpcResult::Ok;
    }

    return IpcResult::NotOk;
}

}  // namespace diagapp

namespace diagapp {

namespace {

class GenericClearDtcUdsServiceApplTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        g_clear_dtc_mode = ClearDtcIpcMode::kFail;
        g_clear_dtc_requests.clear();
        g_clear_dtc_txid = 0U;
    }

    ara::core::StringView rootCtx{"/test/context"};
    ara::diag::MetaInfo metaInfo{};
    ara::diag::CancellationHandler cancellationHandler{};
};

}  // namespace

TEST_F(GenericClearDtcUdsServiceApplTest, EQ1A1_LifecycleLogsArePrinted)
{
    testing::internal::CaptureStdout();

    {
        GenericClearDtcUdsServiceAppl handler(rootCtx);
    }

    const std::string stdoutText = testing::internal::GetCapturedStdout();

    EXPECT_EQ(stdoutText.find("clear dtc constructor called") != std::string::npos, true);
    EXPECT_EQ(stdoutText.find("clear dtc destructor called") != std::string::npos, true);
}

TEST_F(GenericClearDtcUdsServiceApplTest, EQ1A1_HandleMessageBuildsSingleByteRequestWhenIpcFails)
{
    GenericClearDtcUdsServiceAppl handler(rootCtx);
    const std::vector<std::uint8_t> requestData{0x12U, 0x34U};

    auto future = handler.HandleMessage(
        0x99U,
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)future;

    EXPECT_EQ(g_clear_dtc_requests.size(), 1U);
    EXPECT_EQ(g_clear_dtc_requests[0].size(), 1U);
    EXPECT_EQ(g_clear_dtc_requests[0][0], SID_CLEAR_DTC);
}

TEST_F(GenericClearDtcUdsServiceApplTest, EQ1A1_HandleMessageTakesErrorPathForWrongFirstResponse)
{
    GenericClearDtcUdsServiceAppl handler(rootCtx);
    g_clear_dtc_mode = ClearDtcIpcMode::kWrongFirstResponse;
    const std::vector<std::uint8_t> requestData{};

    auto future = handler.HandleMessage(
        SID_CLEAR_DTC,
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)future;

    EXPECT_EQ(g_clear_dtc_requests.size(), 1U);
    EXPECT_EQ(g_clear_dtc_requests[0].size(), 1U);
    EXPECT_EQ(g_clear_dtc_requests[0][0], SID_CLEAR_DTC);
}

TEST_F(GenericClearDtcUdsServiceApplTest, EQ1A1_HandleMessagePollsUntilPositiveResponse)
{
    GenericClearDtcUdsServiceAppl handler(rootCtx);
    g_clear_dtc_mode = ClearDtcIpcMode::kPendingThenPositive;
    const std::vector<std::uint8_t> requestData{0xAAU};

    auto future = handler.HandleMessage(
        SID_CLEAR_DTC,
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)future;

    EXPECT_EQ(g_clear_dtc_requests.size(), 3U);
    EXPECT_EQ(g_clear_dtc_requests[0].size(), 1U);
    EXPECT_EQ(g_clear_dtc_requests[0][0], SID_CLEAR_DTC);
    EXPECT_EQ(g_clear_dtc_requests[1].size(), 2U);
    EXPECT_EQ(g_clear_dtc_requests[1][0], SID_CLEAR_DTC);
    EXPECT_EQ(g_clear_dtc_requests[1][1], g_clear_dtc_txid);
    EXPECT_EQ(g_clear_dtc_requests[2].size(), 2U);
    EXPECT_EQ(g_clear_dtc_requests[2][0], SID_CLEAR_DTC);
    EXPECT_EQ(g_clear_dtc_requests[2][1], g_clear_dtc_txid);
}

}  // namespace diagapp