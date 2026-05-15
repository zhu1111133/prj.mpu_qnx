#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "diag_app_ipc.h"
#include "diag_app_mcu_service_handlers.h"

using ::testing::_;
using ::testing::Invoke;
using ::testing::NiceMock;

namespace diagapp {
namespace {
constexpr std::uint16_t kDidF1EE{0xF1EEU};
constexpr char kSshDisableCmd[] = "sh /etc/init.d/firewallplant.sh disable";
constexpr char kSshEnableCmd[] = "sh /etc/init.d/firewallplant.sh enable";
constexpr char kUartDisableCmd[] = "sh /bin/enable_uart.sh default";
constexpr char kUartEnableCmd[] = "sh /bin/enable_uart.sh rx_enabled";
} // namespace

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
    if (MockDiagAppMcuServiceHandlers::m_stubInstance == nullptr)
    {
        return IpcResult::NotOk;
    }

    return MockDiagAppMcuServiceHandlers::m_stubInstance->IpcSendMsg(transmit_msg);
}

class DiagAppMcuServiceHandlersTest : public ::testing::Test
{
protected:
    NiceMock<MockDiagAppMcuServiceHandlers> mockObj{};

    void SetUp() override
    {
        mcu_service_handler_test_state::Reset();
    }

    void TearDown() override
    {
        mcu_service_handler_test_state::Reset();
    }

    std::vector<std::uint8_t> CreateIOCBIMessage(
        std::uint16_t did,
        std::uint8_t controlParameter,
        const std::vector<std::uint8_t>& controlStateInfo) const
    {
        std::vector<std::uint8_t> message{};
        message.push_back(SID_0x2F);
        message.push_back(static_cast<std::uint8_t>(did >> BITS_PER_BYTE));
        message.push_back(static_cast<std::uint8_t>(did & G_CONST_MASK_VALUE));
        message.push_back(controlParameter);
        message.insert(message.end(), controlStateInfo.begin(), controlStateInfo.end());
        return message;
    }
};

/// UNIT_TEST_SPECIFICATION{
/// IOCBIHandler_0xF1EE()
///
/// A: Aspects/variables being tested
/// (A1) Positive response payload formatting for DID response.
/// (A2) SSH command selection and execution result handling.
/// (A3) UART command selection and execution result handling.
/// (A4) IPC call behavior when send succeeds.
/// (A5) IPC call behavior when send fails.
///
/// BV: Boundary Values
/// [BV1]: Valid controlStateInfo with exactly 2 bytes.
/// [BV2]: controlParameter set to 0x00.
/// [BV3]: system() command return value equal to 0.
/// [BV4]: system() command return value not equal to 0.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Valid DID request forms a 6-byte positive response.
/// [EQ2A2]: SSH disable path sets SSH response byte to 0x01 on success.
/// [EQ3A3]: UART disable path sets UART response byte to 0x01 on success.
/// [EQ4A5]: IPC send returns IpcResult::NotOk after response creation.
///}

TEST_F(DiagAppMcuServiceHandlersTest, IOCBIHandler0xF1EE_EQ1A1_EQ2A2_EQ3A3_BV1_BV2_FormatsPositiveResponse)
{
    const std::uint16_t did = kDidF1EE;
    const std::uint8_t controlParameter = 0x00U;
    const std::vector<std::uint8_t> controlStateInfo{0x00U, 0x00U};

    mcu_service_handler_test_state::g_system_by_command_return[kSshDisableCmd] = 0;
    mcu_service_handler_test_state::g_system_by_command_return[kUartDisableCmd] = 0;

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
    // Valid DID request is prepared with SSH disable and UART disable controls.

    // Act/When
    IOCBIHandler_0xF1EE(did, controlParameter, controlStateInfo);

    // Assert/Then
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands.size(), 2U);
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[0], std::string{kSshDisableCmd});
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[1], std::string{kUartDisableCmd});
}

TEST_F(DiagAppMcuServiceHandlersTest, IOCBIHandler0xF1EE_EQ2A2_BV4_SshDisableFailureSetsOnlySshResponseByteToZero)
{
    const std::uint16_t did = kDidF1EE;
    const std::uint8_t controlParameter = 0x21U;
    const std::vector<std::uint8_t> controlStateInfo{0x00U, 0x01U};

    mcu_service_handler_test_state::g_system_by_command_return[kSshDisableCmd] = 8;
    mcu_service_handler_test_state::g_system_by_command_return[kUartEnableCmd] = 0;

    EXPECT_CALL(mockObj, IpcSendMsg(_))
        .WillOnce(Invoke([&](const std::vector<std::uint8_t>& msg) {
            EXPECT_EQ(msg.size(), 6U);
            EXPECT_EQ(msg[0], SID_0x2F_POS_RES);
            EXPECT_EQ(msg[1], static_cast<std::uint8_t>(did >> BITS_PER_BYTE));
            EXPECT_EQ(msg[2], static_cast<std::uint8_t>(did & G_CONST_MASK_VALUE));
            EXPECT_EQ(msg[3], controlParameter);
            EXPECT_EQ(msg[4], 0x00U);
            EXPECT_EQ(msg[5], 0x01U);
            return IpcResult::Ok;
        }));

    // Arrange/Given
    // SSH disable is configured to fail while UART enable succeeds.

    // Act/When
    IOCBIHandler_0xF1EE(did, controlParameter, controlStateInfo);

    // Assert/Then
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands.size(), 2U);
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[0], std::string{kSshDisableCmd});
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[1], std::string{kUartEnableCmd});
}

TEST_F(DiagAppMcuServiceHandlersTest, IOCBIHandler0xF1EE_EQ3A3_BV4_UartDisableFailureSetsOnlyUartResponseByteToZero)
{
    const std::uint16_t did = kDidF1EE;
    const std::uint8_t controlParameter = 0x22U;
    const std::vector<std::uint8_t> controlStateInfo{0x01U, 0x00U};

    mcu_service_handler_test_state::g_system_by_command_return[kSshEnableCmd] = 0;
    mcu_service_handler_test_state::g_system_by_command_return[kUartDisableCmd] = 6;

    EXPECT_CALL(mockObj, IpcSendMsg(_))
        .WillOnce(Invoke([&](const std::vector<std::uint8_t>& msg) {
            EXPECT_EQ(msg.size(), 6U);
            EXPECT_EQ(msg[0], SID_0x2F_POS_RES);
            EXPECT_EQ(msg[1], static_cast<std::uint8_t>(did >> BITS_PER_BYTE));
            EXPECT_EQ(msg[2], static_cast<std::uint8_t>(did & G_CONST_MASK_VALUE));
            EXPECT_EQ(msg[3], controlParameter);
            EXPECT_EQ(msg[4], 0x01U);
            EXPECT_EQ(msg[5], 0x00U);
            return IpcResult::Ok;
        }));

    // Arrange/Given
    // SSH enable succeeds while UART disable is configured to fail.

    // Act/When
    IOCBIHandler_0xF1EE(did, controlParameter, controlStateInfo);

    // Assert/Then
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands.size(), 2U);
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[0], std::string{kSshEnableCmd});
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[1], std::string{kUartDisableCmd});
}

TEST_F(DiagAppMcuServiceHandlersTest, IOCBIHandler0xF1EE_EQ4A5_SendFailsStillAttemptsIpcSend)
{
    const std::uint16_t did = kDidF1EE;
    const std::uint8_t controlParameter = 0xABU;
    const std::vector<std::uint8_t> controlStateInfo{0x01U, 0x01U};

    mcu_service_handler_test_state::g_system_by_command_return[kSshEnableCmd] = -1;
    mcu_service_handler_test_state::g_system_by_command_return[kUartEnableCmd] = 0;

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
    // Valid DID request is prepared where SSH fails, UART succeeds, and IPC send fails.

    // Act/When
    IOCBIHandler_0xF1EE(did, controlParameter, controlStateInfo);

    // Assert/Then
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands.size(), 2U);
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[0], std::string{kSshEnableCmd});
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[1], std::string{kUartEnableCmd});
}

TEST_F(DiagAppMcuServiceHandlersTest, IOCBIHandler0xF1EE_EQ2A2_BV4_SshEnableFailureSetsOnlySshResponseByteToZero)
{
    const std::uint16_t did = kDidF1EE;
    const std::uint8_t controlParameter = 0x34U;
    const std::vector<std::uint8_t> controlStateInfo{0x01U, 0x00U};

    mcu_service_handler_test_state::g_system_by_command_return[kSshEnableCmd] = 5;
    mcu_service_handler_test_state::g_system_by_command_return[kUartDisableCmd] = 0;

    EXPECT_CALL(mockObj, IpcSendMsg(_))
        .WillOnce(Invoke([&](const std::vector<std::uint8_t>& msg) {
            EXPECT_EQ(msg.size(), 6U);
            EXPECT_EQ(msg[0], SID_0x2F_POS_RES);
            EXPECT_EQ(msg[1], static_cast<std::uint8_t>(did >> BITS_PER_BYTE));
            EXPECT_EQ(msg[2], static_cast<std::uint8_t>(did & G_CONST_MASK_VALUE));
            EXPECT_EQ(msg[3], controlParameter);
            EXPECT_EQ(msg[4], 0x00U);
            EXPECT_EQ(msg[5], 0x01U);
            return IpcResult::Ok;
        }));

    // Arrange/Given
    // SSH enable is configured to fail while UART disable succeeds.

    // Act/When
    IOCBIHandler_0xF1EE(did, controlParameter, controlStateInfo);

    // Assert/Then
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands.size(), 2U);
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[0], std::string{kSshEnableCmd});
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[1], std::string{kUartDisableCmd});
}

TEST_F(DiagAppMcuServiceHandlersTest, IOCBIHandler0xF1EE_EQ3A3_BV4_UartEnableFailureSetsOnlyUartResponseByteToZero)
{
    const std::uint16_t did = kDidF1EE;
    const std::uint8_t controlParameter = 0x56U;
    const std::vector<std::uint8_t> controlStateInfo{0x00U, 0x01U};

    mcu_service_handler_test_state::g_system_by_command_return[kSshDisableCmd] = 0;
    mcu_service_handler_test_state::g_system_by_command_return[kUartEnableCmd] = 9;

    EXPECT_CALL(mockObj, IpcSendMsg(_))
        .WillOnce(Invoke([&](const std::vector<std::uint8_t>& msg) {
            EXPECT_EQ(msg.size(), 6U);
            EXPECT_EQ(msg[0], SID_0x2F_POS_RES);
            EXPECT_EQ(msg[1], static_cast<std::uint8_t>(did >> BITS_PER_BYTE));
            EXPECT_EQ(msg[2], static_cast<std::uint8_t>(did & G_CONST_MASK_VALUE));
            EXPECT_EQ(msg[3], controlParameter);
            EXPECT_EQ(msg[4], 0x01U);
            EXPECT_EQ(msg[5], 0x00U);
            return IpcResult::Ok;
        }));

    // Arrange/Given
    // SSH disable succeeds while UART enable fails.

    // Act/When
    IOCBIHandler_0xF1EE(did, controlParameter, controlStateInfo);

    // Assert/Then
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands.size(), 2U);
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[0], std::string{kSshDisableCmd});
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[1], std::string{kUartEnableCmd});
}

struct IOCBIValidFrameParam
{
    std::uint8_t controlParameter;
    std::vector<std::uint8_t> controlStateInfo;
    std::string expectedFirstCommand;
    std::string expectedSecondCommand;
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
/// (A4) correct system command dispatch based on first two controlStateInfo bytes.
///
/// BV: Boundary Values
/// [BV1]: Minimum safe request size with exactly 2 controlStateInfo bytes.
/// [BV2]: Extended controlStateInfo greater than 2 bytes.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Supported DID dispatches to IOCBIHandler_0xF1EE().
/// [EQ2A2]: Response includes the received controlParameter.
/// [EQ3A3]: Current implementation still creates fixed 6-byte response.
/// [EQ4A4]: Only the first two controlStateInfo bytes drive command selection.
///}

TEST_P(IOCBIHandlerMainParamTest, IOCBIHandlerMain_EQ1A1_EQ2A2_EQ3A3_EQ4A4_BV1_BV2_SupportedDidDispatchesAndSends)
{
    const IOCBIValidFrameParam param = GetParam();

    std::vector<std::uint8_t> rxDataFromMCU{SID_0x2F, 0xF1U, 0xEEU, param.controlParameter};
    rxDataFromMCU.insert(rxDataFromMCU.end(), param.controlStateInfo.begin(), param.controlStateInfo.end());

    EXPECT_EQ(rxDataFromMCU.size(), 4U + param.controlStateInfo.size());

    mcu_service_handler_test_state::g_system_by_command_return[param.expectedFirstCommand] = 0;
    mcu_service_handler_test_state::g_system_by_command_return[param.expectedSecondCommand] = 0;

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
    // Valid IOCBI frame for DID 0xF1EE is prepared with parameterized controlStateInfo.

    // Act/When
    IOCBIHandler_main(rxDataFromMCU);

    // Assert/Then
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands.size(), 2U);
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[0], param.expectedFirstCommand);
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands[1], param.expectedSecondCommand);
}

INSTANTIATE_TEST_SUITE_P(
    IOCBIHandlerMainCases,
    IOCBIHandlerMainParamTest,
    ::testing::Values(
        IOCBIValidFrameParam{0x55U, {0x00U, 0x01U}, kSshDisableCmd, kUartEnableCmd},
        IOCBIValidFrameParam{0x7AU, {0x01U, 0x00U, 0x33U, 0x44U}, kSshEnableCmd, kUartDisableCmd}));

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
///}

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
    // Unsupported DID frame with safe minimum size is prepared.

    // Act/When
    IOCBIHandler_main(rxDataFromMCU);

    // Assert/Then
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands.size(), 0U);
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
///}

TEST_F(DiagAppMcuServiceHandlersTest, RDBIHandlerMain_EQ1A1_BV1_NoOp)
{
    const std::vector<std::uint8_t> rxDataFromMCU{};

    EXPECT_CALL(mockObj, IpcSendMsg(_)).Times(0);

    // Arrange/Given
    // Empty input is prepared for current placeholder implementation.

    // Act/When
    RDBIHandler_main(rxDataFromMCU);

    // Assert/Then
    EXPECT_EQ(mcu_service_handler_test_state::g_system_commands.size(), 0U);
}

} // namespace diagapp