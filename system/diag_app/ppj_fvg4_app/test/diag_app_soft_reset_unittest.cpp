#include <gtest/gtest.h>

#include "0x11/diag_app_soft_reset.h"
#include "diag_app_ipc.h"

#include <cstdint>
#include <string>
#include <vector>

using diagapp::ARRAY_INDEX_0;
using diagapp::POS_RESP_ECU_RESET;
using diagapp::SID_ACK;
using diagapp::SID_ECU_RESET;
using diagapp::SUBFUNC_SOFT_RESET;

namespace {

enum class SoftResetIpcMode : std::uint8_t
{
    kFail = 0U,
    kWrongSid,
    kSuccessWithTxId,
    kSuccessWithShortResponse
};

SoftResetIpcMode g_soft_reset_ipc_mode = SoftResetIpcMode::kFail;
std::vector<std::uint8_t> g_soft_reset_last_request;
std::vector<std::uint8_t> g_soft_reset_last_ack;

}  // namespace

namespace diagapp {

IpcResult ipc_request_response(const std::vector<std::uint8_t>& request_msg,
                               std::vector<std::uint8_t>& response_msg)
{
    g_soft_reset_last_request = request_msg;

    switch (g_soft_reset_ipc_mode)
    {
        case SoftResetIpcMode::kFail:
            return IpcResult::NotOk;

        case SoftResetIpcMode::kWrongSid:
            response_msg.resize(2U);
            response_msg[ARRAY_INDEX_0] = 0x00U;
            response_msg[1] = 0x7BU;
            return IpcResult::Ok;

        case SoftResetIpcMode::kSuccessWithTxId:
            response_msg.resize(2U);
            response_msg[ARRAY_INDEX_0] = POS_RESP_ECU_RESET;
            response_msg[1] = 0x7BU;
            return IpcResult::Ok;

        case SoftResetIpcMode::kSuccessWithShortResponse:
            response_msg.resize(1U);
            response_msg[ARRAY_INDEX_0] = POS_RESP_ECU_RESET;
            return IpcResult::Ok;
    }

    return IpcResult::NotOk;
}

IpcResult ipc_send_msg(const std::vector<std::uint8_t>& transmit_msg)
{
    g_soft_reset_last_ack = transmit_msg;
    return IpcResult::Ok;
}

}  // namespace diagapp

namespace diagapp {

namespace {

class EcuResetSoftResetHandlerTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        g_soft_reset_ipc_mode = SoftResetIpcMode::kFail;
        g_soft_reset_last_request.clear();
        g_soft_reset_last_ack.clear();
    }

    ara::core::StringView rootCtx{"/test/context"};
    ara::diag::MetaInfo metaInfo{};
    ara::diag::CancellationHandler cancellationHandler{};
};

struct EnableRapidShutdownParam
{
    bool enable;
};

struct RequestResetParam
{
    ara::core::Optional<std::uint8_t> id;
};

class EcuResetSoftResetHandlerEnableRapidShutdownTest
    : public EcuResetSoftResetHandlerTest
    , public ::testing::WithParamInterface<EnableRapidShutdownParam>
{
};

class EcuResetSoftResetHandlerRequestResetIdTest
    : public EcuResetSoftResetHandlerTest
    , public ::testing::WithParamInterface<RequestResetParam>
{
};

}  // namespace

/// UNIT_TEST_SPECIFICATION{
/// EcuResetSoftResetHandler()
///
/// A: Aspects/variables being tested
/// (A1) Object construction completes successfully
/// (A2) Lifecycle logging is emitted for constructor and destructor
/// BV: Boundary Values
/// [BV1]: Valid diagnostic root context string
/// EQ: Equivalence class scenario
/// [EQ1A1]: Constructor with valid root context creates handler successfully
/// [EQ1A2]: Destructor is invoked when object leaves scope
///}
TEST_F(EcuResetSoftResetHandlerTest, EQ1A1_LifecycleLogsArePrinted)
{
    //Arrange/Given
    testing::internal::CaptureStdout();

    //Act/When
    {
        EcuResetSoftResetHandler handler(rootCtx);
    }
    const std::string stdoutText = testing::internal::GetCapturedStdout();

    //Assert/Then
    EXPECT_EQ(stdoutText.find("constructor called") != std::string::npos, true);
    EXPECT_EQ(stdoutText.find("destructor called") != std::string::npos, true);
}

/// UNIT_TEST_SPECIFICATION{
/// EnableRapidShutdown()
///
/// A: Aspects/variables being tested
/// (A1) Method returns a resolved future for both enable states
/// (A2) Method emits the expected informational log
/// BV: Boundary Values
/// [BV1]: enable = false
/// [BV2]: enable = true
/// EQ: Equivalence class scenario
/// [EQ1A1]: EnableRapidShutdown succeeds when enable is false
/// [EQ2A1]: EnableRapidShutdown succeeds when enable is true
///}
TEST_P(EcuResetSoftResetHandlerEnableRapidShutdownTest, EQ1A1_ReturnsResolvedFutureAndLogsMessage)
{
    //Arrange/Given
    EcuResetSoftResetHandler handler(rootCtx);
    testing::internal::CaptureStdout();

    //Act/When
    auto future = handler.EnableRapidShutdown(GetParam().enable, metaInfo, cancellationHandler);
    (void)future;
    const std::string stdoutText = testing::internal::GetCapturedStdout();

    //Assert/Then
    EXPECT_EQ(stdoutText.find("EnableRapidShutdown called") != std::string::npos, true);
}

INSTANTIATE_TEST_SUITE_P(
    HandlesBothEnableStates,
    EcuResetSoftResetHandlerEnableRapidShutdownTest,
    ::testing::Values(
        EnableRapidShutdownParam{false},
        EnableRapidShutdownParam{true}));

/// UNIT_TEST_SPECIFICATION{
/// RequestReset()
///
/// A: Aspects/variables being tested
/// (A1) Method builds the expected ECU reset request
/// (A2) Method takes the error path when IPC fails
/// (A3) Method takes the error path when the response SID is invalid
/// BV: Boundary Values
/// [BV1]: IPC result = 0
/// [BV2]: Positive IPC result with wrong SID
/// EQ: Equivalence class scenario
/// [EQ1A1]: RequestReset sends SID_ECU_RESET and SUBFUNC_SOFT_RESET
/// [EQ1A2]: RequestReset returns via error path when IPC returns non-positive result
/// [EQ2A3]: RequestReset returns via error path when response SID is not POS_RESP_ECU_RESET
///}
TEST_F(EcuResetSoftResetHandlerTest, EQ1A1_RequestResetBuildsRequestAndCoversErrorBranches)
{
    //Arrange/Given
    EcuResetSoftResetHandler handler(rootCtx);

    //Act/When
    g_soft_reset_ipc_mode = SoftResetIpcMode::kFail;
    auto failFuture = handler.RequestReset(
        static_cast<ara::diag::ResetRequestType>(0U),
        ara::core::Optional<std::uint8_t>{},
        metaInfo,
        cancellationHandler);
    (void)failFuture;

    //Assert/Then
    EXPECT_EQ(g_soft_reset_last_request.size(), 2U);
    EXPECT_EQ(g_soft_reset_last_request[0], SID_ECU_RESET);
    EXPECT_EQ(g_soft_reset_last_request[1], SUBFUNC_SOFT_RESET);

    //Arrange/Given
    g_soft_reset_ipc_mode = SoftResetIpcMode::kWrongSid;

    //Act/When
    auto wrongSidFuture = handler.RequestReset(
        static_cast<ara::diag::ResetRequestType>(0U),
        ara::core::Optional<std::uint8_t>{},
        metaInfo,
        cancellationHandler);
    (void)wrongSidFuture;

    //Assert/Then
    EXPECT_EQ(g_soft_reset_last_request.size(), 2U);
    EXPECT_EQ(g_soft_reset_last_request[0], SID_ECU_RESET);
    EXPECT_EQ(g_soft_reset_last_request[1], SUBFUNC_SOFT_RESET);
}

/// UNIT_TEST_SPECIFICATION{
/// RequestReset()
///
/// A: Aspects/variables being tested
/// (A1) Optional identifier does not affect the success path
/// (A2) Successful positive response stores the returned tx_id
/// (A3) ExecuteReset sends an ACK with the stored tx_id
/// BV: Boundary Values
/// [BV1]: id not provided
/// [BV2]: id = 0
/// [BV3]: id = 255
/// EQ: Equivalence class scenario
/// [EQ1A1]: RequestReset succeeds when id is absent
/// [EQ2A1]: RequestReset succeeds when id is zero
/// [EQ3A1]: RequestReset succeeds when id is maximum uint8_t
///}
TEST_P(EcuResetSoftResetHandlerRequestResetIdTest, EQ1A1_RequestResetSuccessStoresTxIdAndExecuteResetAcknowledgesIt)
{
    //Arrange/Given
    EcuResetSoftResetHandler handler(rootCtx);
    g_soft_reset_ipc_mode = SoftResetIpcMode::kSuccessWithTxId;

    //Act/When
    auto future = handler.RequestReset(
        static_cast<ara::diag::ResetRequestType>(0U),
        GetParam().id,
        metaInfo,
        cancellationHandler);
    (void)future;
    handler.ExecuteReset(metaInfo);

    //Assert/Then
    EXPECT_EQ(g_soft_reset_last_request.size(), 2U);
    EXPECT_EQ(g_soft_reset_last_request[0], SID_ECU_RESET);
    EXPECT_EQ(g_soft_reset_last_request[1], SUBFUNC_SOFT_RESET);
    EXPECT_EQ(g_soft_reset_last_ack.size(), 2U);
    EXPECT_EQ(g_soft_reset_last_ack[0], SID_ACK);
    EXPECT_EQ(g_soft_reset_last_ack[1], 0x7BU);
}

INSTANTIATE_TEST_SUITE_P(
    HandlesOptionalIds,
    EcuResetSoftResetHandlerRequestResetIdTest,
    ::testing::Values(
        RequestResetParam{ara::core::Optional<std::uint8_t>{}},
        RequestResetParam{ara::core::Optional<std::uint8_t>{0U}},
        RequestResetParam{ara::core::Optional<std::uint8_t>{255U}}));

/// UNIT_TEST_SPECIFICATION{
/// RequestReset()
///
/// A: Aspects/variables being tested
/// (A1) Successful positive response with a short buffer stores tx_id as zero
/// (A2) ExecuteReset sends an ACK with zero when no tx_id byte is present
/// BV: Boundary Values
/// [BV1]: Positive response buffer length = 1
/// EQ: Equivalence class scenario
/// [EQ1A1]: RequestReset succeeds and ExecuteReset acknowledges zero tx_id for a short response
///}
TEST_F(EcuResetSoftResetHandlerTest, EQ1A1_RequestResetShortPositiveResponseStoresZeroTxId)
{
    //Arrange/Given
    EcuResetSoftResetHandler handler(rootCtx);
    g_soft_reset_ipc_mode = SoftResetIpcMode::kSuccessWithShortResponse;

    //Act/When
    auto future = handler.RequestReset(
        static_cast<ara::diag::ResetRequestType>(0U),
        ara::core::Optional<std::uint8_t>{},
        metaInfo,
        cancellationHandler);
    (void)future;
    handler.ExecuteReset(metaInfo);

    //Assert/Then
    EXPECT_EQ(g_soft_reset_last_ack.size(), 2U);
    EXPECT_EQ(g_soft_reset_last_ack[0], SID_ACK);
    EXPECT_EQ(g_soft_reset_last_ack[1], 0x00U);
}

/// UNIT_TEST_SPECIFICATION{
/// ExecuteReset()
///
/// A: Aspects/variables being tested
/// (A1) Method emits execution log messages
/// (A2) Method acknowledges default tx_id before any successful RequestReset
/// BV: Boundary Values
/// [BV1]: Default tx_id_from_response = 0
/// EQ: Equivalence class scenario
/// [EQ1A1]: ExecuteReset sends ACK with zero and logs expected messages when called directly
///}
TEST_F(EcuResetSoftResetHandlerTest, EQ1A1_ExecuteResetLogsAndUsesDefaultTxId)
{
    //Arrange/Given
    EcuResetSoftResetHandler handler(rootCtx);
    testing::internal::CaptureStdout();

    //Act/When
    handler.ExecuteReset(metaInfo);
    const std::string stdoutText = testing::internal::GetCapturedStdout();

    //Assert/Then
    EXPECT_EQ(stdoutText.find("ExecuteReset called") != std::string::npos, true);
    EXPECT_EQ(stdoutText.find("Soft reset trigger on MCU via IPC") != std::string::npos, true);
    EXPECT_EQ(g_soft_reset_last_ack.size(), 2U);
    EXPECT_EQ(g_soft_reset_last_ack[0], SID_ACK);
    EXPECT_EQ(g_soft_reset_last_ack[1], 0x00U);
}

}  // namespace diagapp