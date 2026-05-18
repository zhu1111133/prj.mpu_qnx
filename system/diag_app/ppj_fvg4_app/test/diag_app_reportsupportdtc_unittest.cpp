#include <gtest/gtest.h>

#include "0x19/diag_app_reportsupportdtc.h"
#include "diag_app_ipc.h"

#include <cstdint>
#include <string>
#include <vector>

using diagapp::IpcResult;
using diagapp::MAX_RESP_BUFFER_SIZE;
using diagapp::NRC_78;
using diagapp::NRC_CONDITIONS_NOT_CORRECT;
using diagapp::REPORTSUPPORTEDDTC;
using diagapp::SID_READ_DTC;

namespace {

enum class ReportDtcIpcMode : std::uint8_t
{
    kInitialFail = 0U,
    kInitialWrongResponse,
    kPendingThenConditionNotCorrect,
    kPendingThenTransportFailure,
    kPendingThenSuccess
};

ReportDtcIpcMode g_report_dtc_mode = ReportDtcIpcMode::kInitialFail;
std::vector<std::vector<std::uint8_t>> g_report_dtc_requests;

}  // namespace

namespace diagapp {

IpcResult ipc_request_response(const std::vector<std::uint8_t>& request_msg,
                               std::vector<std::uint8_t>& response_msg)
{
    g_report_dtc_requests.push_back(request_msg);
    response_msg.assign(MAX_RESP_BUFFER_SIZE, 0U);

    switch (g_report_dtc_mode)
    {
        case ReportDtcIpcMode::kInitialFail:
            return IpcResult::NotOk;

        case ReportDtcIpcMode::kInitialWrongResponse:
            if (g_report_dtc_requests.size() == 1U)
            {
                response_msg[0] = 0x00U;
                return IpcResult::Ok;
            }
            return IpcResult::NotOk;

        case ReportDtcIpcMode::kPendingThenConditionNotCorrect:
            if (g_report_dtc_requests.size() == 1U)
            {
                response_msg[0] = NRC_78;
                return IpcResult::Ok;
            }
            response_msg[0] = NRC_CONDITIONS_NOT_CORRECT;
            return IpcResult::Ok;

        case ReportDtcIpcMode::kPendingThenTransportFailure:
            if (g_report_dtc_requests.size() == 1U)
            {
                response_msg[0] = NRC_78;
                return IpcResult::Ok;
            }
            return IpcResult::Busy;

        case ReportDtcIpcMode::kPendingThenSuccess:
            if (g_report_dtc_requests.size() == 1U)
            {
                response_msg[0] = NRC_78;
                return IpcResult::Ok;
            }
            if (g_report_dtc_requests.size() == 2U)
            {
                response_msg[0] = NRC_78;
                return IpcResult::Ok;
            }
            response_msg[0] = 0x55U;
            response_msg[1] = 0x12U;
            response_msg[2] = 0x34U;
            return IpcResult::Ok;
    }

    return IpcResult::NotOk;
}

namespace {

class GenericReadDtcUdsServiceApplTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        g_report_dtc_mode = ReportDtcIpcMode::kInitialFail;
        g_report_dtc_requests.clear();
    }

    ara::core::StringView rootCtx{"/test/context"};
    ara::diag::MetaInfo metaInfo{};
    ara::diag::CancellationHandler cancellationHandler{};
};

}  // namespace

TEST_F(GenericReadDtcUdsServiceApplTest, EQ1A1_LifecycleLogsArePrinted)
{
    testing::internal::CaptureStdout();

    {
        GenericReadDtcUdsServiceAppl handler(rootCtx);
    }

    const std::string stdoutText = testing::internal::GetCapturedStdout();

    EXPECT_EQ(stdoutText.find("DTC constructor called") != std::string::npos, true);
}

TEST_F(GenericReadDtcUdsServiceApplTest, EQ1A1_HandleMessageBuildsInitialRequestWhenTransportFails)
{
    GenericReadDtcUdsServiceAppl handler(rootCtx);
    const std::vector<std::uint8_t> requestData{REPORTSUPPORTEDDTC};

    auto future = handler.HandleMessage(
        SID_READ_DTC,
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)future;

    EXPECT_EQ(g_report_dtc_requests.size(), 1U);
    EXPECT_EQ(g_report_dtc_requests[0].size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[0][0], SID_READ_DTC);
    EXPECT_EQ(g_report_dtc_requests[0][1], REPORTSUPPORTEDDTC);
}

TEST_F(GenericReadDtcUdsServiceApplTest, EQ1A1_HandleMessageTakesErrorPathForNonPendingInitialResponse)
{
    GenericReadDtcUdsServiceAppl handler(rootCtx);
    g_report_dtc_mode = ReportDtcIpcMode::kInitialWrongResponse;
    const std::vector<std::uint8_t> requestData{REPORTSUPPORTEDDTC};

    auto future = handler.HandleMessage(
        SID_READ_DTC,
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)future;

    EXPECT_EQ(g_report_dtc_requests.size(), 1U);
    EXPECT_EQ(g_report_dtc_requests[0].size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[0][0], SID_READ_DTC);
    EXPECT_EQ(g_report_dtc_requests[0][1], REPORTSUPPORTEDDTC);
}

TEST_F(GenericReadDtcUdsServiceApplTest, EQ1A1_HandleMessagePollsAndStopsOnConditionsNotCorrect)
{
    GenericReadDtcUdsServiceAppl handler(rootCtx);
    g_report_dtc_mode = ReportDtcIpcMode::kPendingThenConditionNotCorrect;
    const std::vector<std::uint8_t> requestData{REPORTSUPPORTEDDTC};

    auto future = handler.HandleMessage(
        SID_READ_DTC,
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)future;

    EXPECT_EQ(g_report_dtc_requests.size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[0].size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[0][0], SID_READ_DTC);
    EXPECT_EQ(g_report_dtc_requests[0][1], REPORTSUPPORTEDDTC);
    EXPECT_EQ(g_report_dtc_requests[1].size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[1][0], SID_READ_DTC);
    EXPECT_EQ(g_report_dtc_requests[1][1], REPORTSUPPORTEDDTC);
}

TEST_F(GenericReadDtcUdsServiceApplTest, EQ1A1_HandleMessagePollsAndStopsOnTransportFailure)
{
    GenericReadDtcUdsServiceAppl handler(rootCtx);
    g_report_dtc_mode = ReportDtcIpcMode::kPendingThenTransportFailure;
    const std::vector<std::uint8_t> requestData{REPORTSUPPORTEDDTC};

    auto future = handler.HandleMessage(
        SID_READ_DTC,
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)future;

    EXPECT_EQ(g_report_dtc_requests.size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[0].size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[0][0], SID_READ_DTC);
    EXPECT_EQ(g_report_dtc_requests[0][1], REPORTSUPPORTEDDTC);
    EXPECT_EQ(g_report_dtc_requests[1].size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[1][0], SID_READ_DTC);
    EXPECT_EQ(g_report_dtc_requests[1][1], REPORTSUPPORTEDDTC);
}

TEST_F(GenericReadDtcUdsServiceApplTest, EQ1A1_HandleMessagePollsUntilPositiveResponse)
{
    GenericReadDtcUdsServiceAppl handler(rootCtx);
    g_report_dtc_mode = ReportDtcIpcMode::kPendingThenSuccess;
    const std::vector<std::uint8_t> requestData{REPORTSUPPORTEDDTC};

    auto future = handler.HandleMessage(
        SID_READ_DTC,
        ara::core::Span<const std::uint8_t>(requestData),
        metaInfo,
        cancellationHandler);
    (void)future;

    EXPECT_EQ(g_report_dtc_requests.size(), 3U);
    EXPECT_EQ(g_report_dtc_requests[0].size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[0][0], SID_READ_DTC);
    EXPECT_EQ(g_report_dtc_requests[0][1], REPORTSUPPORTEDDTC);
    EXPECT_EQ(g_report_dtc_requests[1].size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[1][0], SID_READ_DTC);
    EXPECT_EQ(g_report_dtc_requests[1][1], REPORTSUPPORTEDDTC);
    EXPECT_EQ(g_report_dtc_requests[2].size(), 2U);
    EXPECT_EQ(g_report_dtc_requests[2][0], SID_READ_DTC);
    EXPECT_EQ(g_report_dtc_requests[2][1], REPORTSUPPORTEDDTC);
}

}  // namespace diagapp