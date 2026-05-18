#include <gtest/gtest.h>

#include <cstdint>
#include <limits>
#include <string>
#include <vector>

#include "diag_app_ipc.h"
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

#include "../diag_app_read.h"
#include "../ServiceValidationApp.h"
#include "../statemachineinoutproxy.hpp"

namespace diagapp_exe_ipc_test_state {

int g_getchan_rx_ret = 0;
int g_getchan_tx_ret = 0;
int g_init_rx_ret = 0;
int g_init_tx_ret = 0;
int g_config_rx_ret = 0;
int g_config_tx_ret = 0;
int g_init_call_idx = 0;
int g_config_call_idx = 0;

int g_send_ret = std::numeric_limits<int>::min();
int g_recv_ret = 0;

void Reset()
{
    g_getchan_rx_ret = 0;
    g_getchan_tx_ret = 0;
    g_init_rx_ret = 0;
    g_init_tx_ret = 0;
    g_config_rx_ret = 0;
    g_config_tx_ret = 0;
    g_init_call_idx = 0;
    g_config_call_idx = 0;
    g_send_ret = std::numeric_limits<int>::min();
    g_recv_ret = 0;
}

} // namespace diagapp_exe_ipc_test_state

extern "C" {

int hb_ipcfhal_send(const uint8_t* data, int len, ipcfhal_chan_t* channel)
{
    static_cast<void>(data);
    static_cast<void>(channel);
    if (diagapp_exe_ipc_test_state::g_send_ret == std::numeric_limits<int>::min()) {
        return len;
    }
    return diagapp_exe_ipc_test_state::g_send_ret;
}

int32_t hb_ipcfhal_recv(uint8_t* frame, uint32_t len, uint32_t timeout_ms, ipcfhal_chan_t* channel)
{
    static_cast<void>(timeout_ms);
    static_cast<void>(channel);

    if (diagapp_exe_ipc_test_state::g_recv_ret > 0) {
        const uint32_t payload = static_cast<uint32_t>(diagapp_exe_ipc_test_state::g_recv_ret);
        if ((frame != nullptr) && (len >= payload)) {
            for (uint32_t i = 0; i < payload; ++i) {
                frame[i] = static_cast<uint8_t>(i + 1U);
            }
        }
    }

    return diagapp_exe_ipc_test_state::g_recv_ret;
}

int hb_ipcfhal_getchan_byjson(const char* name, ipcfhal_chan_t* chan, const char* json_path)
{
    static_cast<void>(chan);
    static_cast<void>(json_path);
    if (name == nullptr) {
        return -1;
    }

    const std::string cfg_name{name};
    if (cfg_name.find("ch2") != std::string::npos) {
        return diagapp_exe_ipc_test_state::g_getchan_rx_ret;
    }
    if (cfg_name.find("ch3") != std::string::npos) {
        return diagapp_exe_ipc_test_state::g_getchan_tx_ret;
    }
    return 0;
}

int hb_ipcfhal_init(ipcfhal_chan_t* chan)
{
    static_cast<void>(chan);
    ++diagapp_exe_ipc_test_state::g_init_call_idx;
    if (diagapp_exe_ipc_test_state::g_init_call_idx == 1) {
        return diagapp_exe_ipc_test_state::g_init_rx_ret;
    }
    return diagapp_exe_ipc_test_state::g_init_tx_ret;
}

int hb_ipcfhal_config(ipcfhal_chan_t* chan)
{
    static_cast<void>(chan);
    ++diagapp_exe_ipc_test_state::g_config_call_idx;
    if (diagapp_exe_ipc_test_state::g_config_call_idx == 1) {
        return diagapp_exe_ipc_test_state::g_config_rx_ret;
    }
    return diagapp_exe_ipc_test_state::g_config_tx_ret;
}

int hb_ipcfhal_deinit(ipcfhal_chan_t* chan)
{
    static_cast<void>(chan);
    return 0;
}

unsigned int sleep(unsigned int seconds)
{
    static_cast<void>(seconds);
    return 0U;
}

} // extern "C"

namespace diagapp {

MyReadWrite::MyReadWrite(const ara::core::StringView& root_ctx)
    : DataIdentifier_MyPort(ara::core::InstanceSpecifier(root_ctx), {})
{
}

ara::core::Future<DataIdentifier_MyPort::Output> MyReadWrite::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    static_cast<void>(meta_info);
    static_cast<void>(cancellation_handler);
    return ara::core::Future<DataIdentifier_MyPort::Output>{};
}

Read_OTA_Mode::Read_OTA_Mode(const ara::core::StringView& root_ctx)
    : DataIdentifier_MyPort(ara::core::InstanceSpecifier(root_ctx), {})
{
}

ara::core::Future<DataIdentifier_MyPort::Output> Read_OTA_Mode::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    static_cast<void>(meta_info);
    static_cast<void>(cancellation_handler);
    return ara::core::Future<DataIdentifier_MyPort::Output>{};
}

Read_Active_Session::Read_Active_Session(const ara::core::StringView& root_ctx)
    : DataIdentifier_MyPort(ara::core::InstanceSpecifier(root_ctx), {})
{
}

ara::core::Future<DataIdentifier_MyPort::Output> Read_Active_Session::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    static_cast<void>(meta_info);
    static_cast<void>(cancellation_handler);
    return ara::core::Future<DataIdentifier_MyPort::Output>{};
}

void ProcessIncomingMcuMessage()
{
}

} // namespace diagapp

namespace ara {
namespace diag {
namespace swc1 {

ServiceValidationAppl::ServiceValidationAppl(const ara::core::StringView& root_ctx)
    : ara::diag::ServiceValidation(root_ctx)
{
}

ServiceValidationAppl::~ServiceValidationAppl() = default;

ara::core::Future<void> ServiceValidationAppl::Validate(ara::core::Span<const std::uint8_t> requestData,
                                                        const ara::diag::MetaInfo& metaInfo)
{
    static_cast<void>(requestData);
    static_cast<void>(metaInfo);
    return ara::core::Future<void>{};
}

ara::core::Future<void> ServiceValidationAppl::Confirmation(ara::diag::ConfirmationStatusType status,
                                                            const ara::diag::MetaInfo& metaInfo)
{
    static_cast<void>(status);
    static_cast<void>(metaInfo);
    return ara::core::Future<void>{};
}

} // namespace swc1
} // namespace diag
} // namespace ara

StateMachineInOutProxy::StateMachineInOutProxy(const std::string& f_name,
                                               const std::string& f_smsID,
                                               const std::string& f_toID)
    : m_smsProxy(nullptr)
    , m_toProxy(nullptr)
    , m_name(f_name)
    , m_isConnected(true)
{
    static_cast<void>(f_smsID);
    static_cast<void>(f_toID);
}

StateMachineInOutProxy::~StateMachineInOutProxy() = default;

bool StateMachineInOutProxy::setState(uint32_t f_targetState, std::chrono::milliseconds timeout) const
{
    static_cast<void>(f_targetState);
    static_cast<void>(timeout);
    return true;
}

bool StateMachineInOutProxy::getState(std::string& out_state, bool& out_inTransition)
{
    out_state = "S_On";
    out_inTransition = false;
    return true;
}

void StateMachineInOutProxy::SetStateChangeCallback(const std::function<void(const std::string&, bool)>& callback)
{
    m_stateChangeCallback = callback;
}

namespace {

class DiagAppExeIpcTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        diagapp_exe_ipc_test_state::Reset();
    }
};

} // namespace

/// UNIT_TEST_SPECIFICATION{
/// initialize_ipc()
///
/// A: Aspects/variables being tested
/// (A1) RX get-channel failure handling.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: RX channel lookup fails and initialization returns false.
/// }
TEST_F(DiagAppExeIpcTest, InitializeIpc_EQ1A1_RxGetChannelFailsReturnsFalse)
{
    diagapp_exe_ipc_test_state::g_getchan_rx_ret = -1;

    // Arrange/Given
    // RX channel acquisition fails.

    // Act/When
    const bool result = diagapp::initialize_ipc();

    // Assert/Then
    EXPECT_FALSE(result);
}

/// UNIT_TEST_SPECIFICATION{
/// initialize_ipc()
///
/// A: Aspects/variables being tested
/// (A1) Happy-path initialization across RX and TX channels.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: All HAL calls succeed and initialization returns true.
/// }
TEST_F(DiagAppExeIpcTest, InitializeIpc_EQ1A1_AllHalCallsSucceedReturnsTrue)
{
    // Arrange/Given
    // All HAL operations are successful.

    // Act/When
    const bool result = diagapp::initialize_ipc();

    // Assert/Then
    EXPECT_TRUE(result);
}



/// UNIT_TEST_SPECIFICATION{
/// ipc_receive_msg()
///
/// A: Aspects/variables being tested
/// (A1) Timeout mapping to IpcResult::Timeout.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Lower-layer recv returns -IPCF_HAL_E_TIMEOUT.
/// }
TEST_F(DiagAppExeIpcTest, IpcReceiveMsg_EQ1A1_TimeoutReturnsTimeout)
{
    diagapp_exe_ipc_test_state::g_recv_ret = -IPCF_HAL_E_TIMEOUT;
    std::vector<std::uint8_t> response{};

    // Arrange/Given
    // Receive reports timeout.

    // Act/When
    const diagapp::IpcResult result = diagapp::ipc_receive_msg(response, 16U, 100);

    // Assert/Then
    EXPECT_EQ(result, diagapp::IpcResult::Timeout);
}

/// UNIT_TEST_SPECIFICATION{
/// ipc_receive_msg()
///
/// A: Aspects/variables being tested
/// (A1) Successful receive resizes output buffer to actual payload length.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Lower-layer recv returns positive payload length.
/// }
TEST_F(DiagAppExeIpcTest, IpcReceiveMsg_EQ1A1_PositiveLengthResizesBuffer)
{
    diagapp_exe_ipc_test_state::g_recv_ret = 4;
    std::vector<std::uint8_t> response{};

    // Arrange/Given
    // Receive returns 4 bytes.

    // Act/When
    const diagapp::IpcResult result = diagapp::ipc_receive_msg(response, 32U, 100);

    // Assert/Then
    EXPECT_EQ(result, diagapp::IpcResult::Ok);
    ASSERT_EQ(response.size(), 4U);
    EXPECT_EQ(response[0], 1U);
    EXPECT_EQ(response[3], 4U);
}

/// UNIT_TEST_SPECIFICATION{
/// ipc_request_response()
///
/// A: Aspects/variables being tested
/// (A1) Response-length boundary validation after successful send.
///
/// BV: Boundary Values
/// [BV1]: response_msg has zero size and zero capacity.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: API returns LengthTooSmall when response buffer cannot hold data.
/// }
TEST_F(DiagAppExeIpcTest, IpcRequestResponse_EQ1A1_BV1_EmptyResponseBufferReturnsLengthTooSmall)
{
    const std::vector<std::uint8_t> request{0x2FU, 0xF1U, 0xEEU};
    std::vector<std::uint8_t> response{};

    // Arrange/Given
    // Send succeeds and response buffer has no capacity.

    // Act/When
    const diagapp::IpcResult result = diagapp::ipc_request_response(request, response);

    // Assert/Then
    EXPECT_EQ(result, diagapp::IpcResult::LengthTooSmall);
}

