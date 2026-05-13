#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <atomic>
#include <cstdint>
#include <vector>

#include "diag_app_ipc.h"
#include "diag_app_mcu_service_handlers.h"

using ::testing::_;
using ::testing::ElementsAre;
using ::testing::Invoke;
using ::testing::NiceMock;

namespace ipc_impl {
std::atomic<bool> g_ipc_ready{false};
}

namespace diagapp {

class MockDiagAppMcuGenericReceiver
{
public:
    static MockDiagAppMcuGenericReceiver* m_stubInstance;

    MockDiagAppMcuGenericReceiver()
    {
        m_stubInstance = this;
    }

    ~MockDiagAppMcuGenericReceiver()
    {
        m_stubInstance = nullptr;
    }

    MOCK_METHOD(IpcResult, IpcReceiveMsg, (std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms));
    MOCK_METHOD(void, IOCBIHandlerMain, (const std::vector<std::uint8_t>& rxBuffer));
    MOCK_METHOD(void, RDBIHandlerMain, (const std::vector<std::uint8_t>& rxBuffer));
};

MockDiagAppMcuGenericReceiver* MockDiagAppMcuGenericReceiver::m_stubInstance = nullptr;

IpcResult ipc_receive_msg(std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms)
{
    return MockDiagAppMcuGenericReceiver::m_stubInstance->IpcReceiveMsg(buf, max_len, timeout_ms);
}

void IOCBIHandler_main(const std::vector<std::uint8_t>& rxBuffer)
{
    MockDiagAppMcuGenericReceiver::m_stubInstance->IOCBIHandlerMain(rxBuffer);
}

void RDBIHandler_main(const std::vector<std::uint8_t>& rxBuffer)
{
    MockDiagAppMcuGenericReceiver::m_stubInstance->RDBIHandlerMain(rxBuffer);
}

class DiagAppMcuGenericReceiverTest : public ::testing::Test
{
protected:
    NiceMock<MockDiagAppMcuGenericReceiver> mockObj;

    void SetUp() override
    {
        ipc_impl::g_ipc_ready.store(false, std::memory_order_release);
    }

    void TearDown() override {}
};

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Early return when IPC is not ready.
/// (A2) No receive attempt before IPC is initialized.
///
/// BV: Boundary Values
/// [BV1]: g_ipc_ready set to false.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Function exits immediately without calling ipc_receive_msg().
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_BV1_IpcNotReadyReturnsWithoutReceive)
{
    ipc_impl::g_ipc_ready.store(false, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, _, _)).Times(0);
    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    // Arrange/Given
    // IPC global readiness flag is false.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    SUCCEED();
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Receive call argument propagation.
/// (A2) Empty-buffer early return after successful receive.
/// (A3) No handler dispatch for empty payload.
///
/// BV: Boundary Values
/// [BV1]: Successful receive with zero payload bytes.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: ipc_receive_msg() returns Ok and rxBuffer remains empty.
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_BV1_EmptyBufferDoesNotDispatchHandlers)
{
    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, MAX_RESP_BUFFER_SIZE, 1800))
        .WillOnce(Invoke([](std::vector<std::uint8_t>& buf, std::size_t, std::int32_t) {
            buf.clear();
            return IpcResult::Ok;
        }));
    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    // Arrange/Given
    // IPC is ready and receive returns success with an empty payload.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    SUCCEED();
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Timeout handling from ipc_receive_msg().
/// (A2) No service dispatch when receive times out.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: ipc_receive_msg() returns IpcResult::Timeout.
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_TimeoutDoesNotDispatchHandlers)
{
    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, MAX_RESP_BUFFER_SIZE, 1800))
        .WillOnce(Invoke([](std::vector<std::uint8_t>&, std::size_t, std::int32_t) {
            return IpcResult::Timeout;
        }));
    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    ProcessIncomingMcuMessage();

    SUCCEED();
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Generic receive failure handling from ipc_receive_msg().
/// (A2) No service dispatch when receive is not successful.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: ipc_receive_msg() returns IpcResult::NotOk.
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_ReceiveFailureDoesNotDispatchHandlers)
{
    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, MAX_RESP_BUFFER_SIZE, 1800))
        .WillOnce(Invoke([](std::vector<std::uint8_t>&, std::size_t, std::int32_t) {
            return IpcResult::NotOk;
        }));
    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    ProcessIncomingMcuMessage();

    SUCCEED();
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) 0x2F service-ID dispatch to IOCBIHandler_main().
/// (A2) Forwarding of the received 6-byte MCU frame to IOCBI handler.
/// (A3) No RDBI dispatch for IOCBI service frames.
///
/// BV: Boundary Values
/// [BV1]: Minimum safe non-empty frame size of 6 bytes required by production indexing.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Service ID 0x2F routes to IOCBIHandler_main().
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_BV1_Service2FDispatchesToIocbiHandler)
{
    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, MAX_RESP_BUFFER_SIZE, 1800))
        .WillOnce(Invoke([](std::vector<std::uint8_t>& buf, std::size_t, std::int32_t) {
            buf = {0x2FU, 0xF1U, 0xEEU, 0x03U, 0x00U, 0x01U};
            return IpcResult::Ok;
        }));
    EXPECT_CALL(mockObj, IOCBIHandlerMain(ElementsAre(0x2FU, 0xF1U, 0xEEU, 0x03U, 0x00U, 0x01U))).Times(1);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    // Arrange/Given
    // IPC is ready and a valid 0x2F MCU frame is received.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    SUCCEED();
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) 0x22 service-ID dispatch to RDBIHandler_main().
/// (A2) Forwarding of the received 6-byte MCU frame to RDBI handler.
/// (A3) No IOCBI dispatch for RDBI service frames.
///
/// BV: Boundary Values
/// [BV1]: Minimum safe non-empty frame size of 6 bytes required by production indexing.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Service ID 0x22 routes to RDBIHandler_main().
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_BV1_Service22DispatchesToRdbiHandler)
{
    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, MAX_RESP_BUFFER_SIZE, 1800))
        .WillOnce(Invoke([](std::vector<std::uint8_t>& buf, std::size_t, std::int32_t) {
            buf = {0x22U, 0x04U, 0x58U, 0x00U, 0x00U, 0x00U};
            return IpcResult::Ok;
        }));
    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(ElementsAre(0x22U, 0x04U, 0x58U, 0x00U, 0x00U, 0x00U))).Times(1);

    // Arrange/Given
    // IPC is ready and a valid 0x22 MCU frame is received.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    SUCCEED();
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Unsupported service-ID handling.
/// (A2) No IOCBI/RDBI dispatch for unknown SID.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Non-0x2F and non-0x22 SID enters default switch branch.
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_UnknownServiceDoesNotDispatchHandlers)
{
    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, MAX_RESP_BUFFER_SIZE, 1800))
        .WillOnce(Invoke([](std::vector<std::uint8_t>& buf, std::size_t, std::int32_t) {
            buf = {0x19U, 0x02U, 0xAFU};
            return IpcResult::Ok;
        }));
    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    ProcessIncomingMcuMessage();

    SUCCEED();
}

} // namespace diagapp