#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <map>
#include <cstdint>
#include <string>
#include <vector>

#include "diag_app_ipc.h"
#include "diag_app_mcu_service_handlers.h"

using ::testing::_;
using ::testing::Invoke;
using ::testing::NiceMock;

namespace diagapp {

namespace mcu_service_handler_test_state {

std::map<std::string, int> g_system_by_command_return{};
std::vector<std::string> g_system_commands{};

void Reset()
{
    g_system_by_command_return.clear();
    g_system_commands.clear();
}

} // namespace mcu_service_handler_test_state

extern "C" int system(const char* command)
{
    if (command == nullptr)
    {
        return -1;
    }

    const std::string cmd{command};
    mcu_service_handler_test_state::g_system_commands.push_back(cmd);

    const auto it = mcu_service_handler_test_state::g_system_by_command_return.find(cmd);
    if (it == mcu_service_handler_test_state::g_system_by_command_return.end())
    {
        return 0;
    }

    return it->second;
}

class MockDiagAppMcuServiceHandlers
{
public:
    static MockDiagAppMcuServiceHandlers* m_stubInstance;

    MockDiagAppMcuServiceHandlers()
    {
        m_stubInstance = this;
    }

    ~MockDiagAppMcuServiceHandlers()
    {
        m_stubInstance = nullptr;
    }

    MOCK_METHOD(IpcResult, IpcSendMsg, (const std::vector<std::uint8_t>& transmit_msg));
};

MockDiagAppMcuServiceHandlers* MockDiagAppMcuServiceHandlers::m_stubInstance = nullptr;

IpcResult ipc_send_msg(const std::vector<std::uint8_t>& transmit_msg)
{
    return MockDiagAppMcuServiceHandlers::m_stubInstance->IpcSendMsg(transmit_msg);
}

class DiagAppMcuServiceHandlersTest : public ::testing::Test
{
protected:
    NiceMock<MockDiagAppMcuServiceHandlers> mockObj;

    void SetUp() override
    {
        mcu_service_handler_test_state::Reset();
    }

    void TearDown() override {}
};

/// UNIT_TEST_SPECIFICATION{
/// IOCBIHandler_0xF1EE()
///
/// A: Aspects/variables being tested
/// (A1) Positive response payload formatting for DID response.
/// (A2) IPC call behavior when send succeeds.
/// (A3) IPC call behavior when send fails.
///
/// BV: Boundary Values
/// [BV1]: Valid controlStateInfo with 2 bytes.
/// [BV2]: controlParameter set to 0x00.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Valid DID request forms a 6-byte positive response.
/// [EQ2A2]: send returns IpcResult::Ok.
/// [EQ3A3]: send returns IpcResult::NotOk.
///
/// NOTE:
/// Response bytes reflect the result of SSH/UART command execution.
/// }

TEST_F(DiagAppMcuServiceHandlersTest, IOCBIHandler0xF1EE_EQ1A1_BV1_BV2_FormatsPositiveResponse)
{
    const std::uint16_t did = 0xF1EEU;
    const std::uint8_t controlParameter = 0x00U;
    const std::vector<std::uint8_t> controlStateInfo{0x00U, 0x00U};

    mcu_service_handler_test_state::g_system_by_command_return["sh /etc/init.d/firewallplant.sh disable"] = 0;
    mcu_service_handler_test_state::g_system_by_command_return["sh /system/bin/enable_uart.sh default"] = 0;

    EXPECT_CALL(mockObj, IpcSendMsg(_))
        .WillOnce(Invoke([&](const std::vector<std::uint8_t>& msg) {
            EXPECT_EQ(msg.size(), 6U);
            EXPECT_EQ(msg[0], SID_0x2F_POS_RES);
            EXPECT_EQ(msg[1], static_cast<std::uint8_t>(did >> BITS_PER_BYTE));
            EXPECT_EQ(msg[2], static_cast<std::uint8_t>(did & G_CONST_MASK_VALUE));
            EXPECT_EQ(msg[3], controlParameter);
            EXPECT_EQ(msg[4], 0x01U);
            EXPECT_EQ(msg[5], 0x01U);
            return IpcResult::Ok;
        }));

    // Arrange/Given
    // Valid DID, control parameter and empty CSI are prepared.

    // Act/When
    IOCBIHandler_0xF1EE(did, controlParameter, controlStateInfo);

    // Assert/Then
    SUCCEED();
}

TEST_F(DiagAppMcuServiceHandlersTest, IOCBIHandler0xF1EE_EQ3A3_SendFailsStillAttemptsIpcSend)
{
    const std::uint16_t did = 0xF1EEU;
    const std::uint8_t controlParameter = 0xABU;
    const std::vector<std::uint8_t> controlStateInfo{0x01U, 0x01U};

    mcu_service_handler_test_state::g_system_by_command_return["sh /etc/init.d/firewallplant.sh enable"] = -1;
    mcu_service_handler_test_state::g_system_by_command_return["sh /system/bin/enable_uart.sh rx_enabled"] = 0;

    EXPECT_CALL(mockObj, IpcSendMsg(_))
        .WillOnce(Invoke([&](const std::vector<std::uint8_t>& msg) {
            EXPECT_EQ(msg.size(), 6U);
            EXPECT_EQ(msg[0], SID_0x2F_POS_RES);
            EXPECT_EQ(msg[1], 0xF1U);
            EXPECT_EQ(msg[2], 0xEEU);
            EXPECT_EQ(msg[3], controlParameter);
            EXPECT_EQ(msg[4], 0x00U);
            EXPECT_EQ(msg[5], 0x01U);
            return IpcResult::NotOk;
        }));

    // Arrange/Given
    // Valid DID request where IPC send returns failure.

    // Act/When
    IOCBIHandler_0xF1EE(did, controlParameter, controlStateInfo);

    // Assert/Then
    SUCCEED();
}

struct IOCBIValidFrameParam
{
    std::uint8_t controlParameter;
    std::vector<std::uint8_t> controlStateInfo;
};

class IOCBIHandlerMainParamTest : public DiagAppMcuServiceHandlersTest,
                                  public ::testing::WithParamInterface<IOCBIValidFrameParam>
{
};

/// UNIT_TEST_SPECIFICATION{
/// IOCBIHandler_main()
///
/// A: Aspects/variables being tested
/// (A1) DID parsing for supported DID 0xF1EE.
/// (A2) controlParameter propagation to response.
/// (A3) handling of variable controlStateInfo length without affecting response format.
///
/// BV: Boundary Values
/// [BV1]: Minimum safe request size with exactly 2 controlStateInfo bytes.
/// [BV2]: Extended controlStateInfo (>2 bytes).
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Supported DID dispatches to IOCBIHandler_0xF1EE().
/// [EQ2A2]: Response includes the received controlParameter.
/// [EQ3A3]: Current implementation still creates fixed 6-byte response.
///
/// NOTE:
/// Invalid short frames are not tested because IOCBIHandler_main() performs unchecked
/// vector indexing and would hit undefined behavior instead of deterministic error handling.
/// }

TEST_P(IOCBIHandlerMainParamTest, IOCBIHandlerMain_EQ1A1_EQ2A2_BV1_BV2_SupportedDidDispatchesAndSends)
{
    const IOCBIValidFrameParam param = GetParam();

    std::vector<std::uint8_t> rxDataFromMCU{SID_0x2F, 0xF1U, 0xEEU, param.controlParameter};
    rxDataFromMCU.insert(rxDataFromMCU.end(), param.controlStateInfo.begin(), param.controlStateInfo.end());

    ASSERT_GE(rxDataFromMCU.size(), 6U);

    EXPECT_CALL(mockObj, IpcSendMsg(_))
        .WillOnce(Invoke([&](const std::vector<std::uint8_t>& msg) {
            EXPECT_EQ(msg.size(), 6U);
            EXPECT_EQ(msg[0], SID_0x2F_POS_RES);
            EXPECT_EQ(msg[1], 0xF1U);
            EXPECT_EQ(msg[2], 0xEEU);
            EXPECT_EQ(msg[3], param.controlParameter);
            EXPECT_EQ(msg[4], 0x01U);
            EXPECT_EQ(msg[5], 0x01U);
            return IpcResult::Ok;
        }));

    // Arrange/Given
    // Valid IOCBI frame for DID 0xF1EE with parameterized CSI payload.

    // Act/When
    IOCBIHandler_main(rxDataFromMCU);

    // Assert/Then
    SUCCEED();
}

INSTANTIATE_TEST_CASE_P(
    IOCBIHandlerMainCases,
    IOCBIHandlerMainParamTest,
    ::testing::Values(
        IOCBIValidFrameParam{0x55U, {0x00U, 0x01U}},
        IOCBIValidFrameParam{0x7AU, {0x01U, 0x00U, 0x33U, 0x44U}}));

/// UNIT_TEST_SPECIFICATION{
/// IOCBIHandler_main()
///
/// A: Aspects/variables being tested
/// (A1) Unsupported DID default-switch path behavior.
/// (A2) No IPC send for unsupported DID.
///
/// BV: Boundary Values
/// [BV1]: Minimum safe request size with unsupported DID.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: DID not equal to 0xF1EE does not call ipc_send_msg().
/// }

TEST_F(DiagAppMcuServiceHandlersTest, IOCBIHandlerMain_EQ1A1_BV1_UnsupportedDidDoesNotSend)
{
    const std::vector<std::uint8_t> rxDataFromMCU{
        SID_0x2F,
        0x12U,
        0x34U,
        0x44U,
        0x01U,
        0x02U};

    EXPECT_CALL(mockObj, IpcSendMsg(_)).Times(0);

    // Arrange/Given
    // Unsupported DID frame with safe minimum size.

    // Act/When
    IOCBIHandler_main(rxDataFromMCU);

    // Assert/Then
    SUCCEED();
}

/// UNIT_TEST_SPECIFICATION{
/// RDBIHandler_main()
///
/// A: Aspects/variables being tested
/// (A1) Current no-op behavior.
/// (A2) No external IPC send side effects.
///
/// BV: Boundary Values
/// [BV1]: Empty input buffer.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Function returns without touching IPC path.
/// }

TEST_F(DiagAppMcuServiceHandlersTest, RDBIHandlerMain_EQ1A1_BV1_NoOp)
{
    const std::vector<std::uint8_t> rxDataFromMCU{};

    EXPECT_CALL(mockObj, IpcSendMsg(_)).Times(0);

    // Arrange/Given
    // Empty input for current placeholder implementation.

    // Act/When
    RDBIHandler_main(rxDataFromMCU);

    // Assert/Then
    SUCCEED();
}

} // namespace diagapp
