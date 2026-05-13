// *************************************************************************
// *                                                                       *
// *                      ROBERT BOSCH GMBH                                *
// *                          STUTTGART                                    *
// *                                                                       *
// *          Alle Rechte vorbehalten - All rights reserved                *
// *                                                                       *
// *************************************************************************

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "diag_app_ipc.h"
#include "diag_app_mcu_service_handlers.h"

using ::testing::_;
using ::testing::Invoke;
using ::testing::NiceMock;

namespace ipc_impl {
std::atomic<bool> g_ipc_ready{false};
} // namespace ipc_impl

namespace diagapp {

namespace {
constexpr std::int32_t kExpectedTimeoutMs{1800};
} // namespace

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
    MOCK_METHOD(void, IOCBIHandlerMain, (const std::vector<std::uint8_t>& rxDataFromMCU));
    MOCK_METHOD(void, RDBIHandlerMain, (const std::vector<std::uint8_t>& rxDataFromMCU));
};

MockDiagAppMcuGenericReceiver* MockDiagAppMcuGenericReceiver::m_stubInstance = nullptr;

IpcResult ipc_receive_msg(std::vector<std::uint8_t>& buf, std::size_t max_len, std::int32_t timeout_ms)
{
    if (MockDiagAppMcuGenericReceiver::m_stubInstance == nullptr)
    {
        return IpcResult::NotOk;
    }

    return MockDiagAppMcuGenericReceiver::m_stubInstance->IpcReceiveMsg(buf, max_len, timeout_ms);
}

void IOCBIHandler_main(const std::vector<std::uint8_t>& rxDataFromMCU)
{
    if (MockDiagAppMcuGenericReceiver::m_stubInstance != nullptr)
    {
        MockDiagAppMcuGenericReceiver::m_stubInstance->IOCBIHandlerMain(rxDataFromMCU);
    }
}

void RDBIHandler_main(const std::vector<std::uint8_t>& rxDataFromMCU)
{
    if (MockDiagAppMcuGenericReceiver::m_stubInstance != nullptr)
    {
        MockDiagAppMcuGenericReceiver::m_stubInstance->RDBIHandlerMain(rxDataFromMCU);
    }
}

class DiagAppMcuGenericReceiverTest : public ::testing::Test
{
protected:
    NiceMock<MockDiagAppMcuGenericReceiver> mockObj{};

    void SetUp() override
    {
        ipc_impl::g_ipc_ready.store(false, std::memory_order_release);
    }

    void TearDown() override
    {
        ipc_impl::g_ipc_ready.store(false, std::memory_order_release);
    }
};



/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Early return when IPC is not ready.
/// (A2) ipc_receive_msg() is not called when IPC is not ready.
/// (A3) No handler dispatch occurs when IPC is not ready.
///
/// BV: Boundary Values
/// [BV1]: IPC ready flag is false.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Function returns immediately when g_ipc_ready is false.
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_BV1_IpcNotReadyReturnsWithoutReceiving)
{
    EXPECT_CALL(mockObj, IpcReceiveMsg(_, _, _)).Times(0);
    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    // Arrange/Given
    // IPC ready flag is false.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    EXPECT_EQ(ipc_impl::g_ipc_ready.load(std::memory_order_acquire), false);
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Timeout handling for ipc_receive_msg().
/// (A2) Generic receive failure handling for non-Ok and non-Timeout results.
/// (A3) No service handler dispatch on receive error.
///
/// BV: Boundary Values
/// [BV1]: ipc_receive_msg() returns IpcResult::Timeout.
/// [BV2]: ipc_receive_msg() returns IpcResult::NotOk.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Timeout result returns without IOCBI or RDBI dispatch.
/// [EQ2A2]: Non-Timeout error result returns without IOCBI or RDBI dispatch.
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_BV1_TimeoutReturnsWithoutDispatch)
{
    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, _, _))
        .WillOnce(Invoke([&](std::vector<std::uint8_t>& rxBuffer, std::size_t maxLen, std::int32_t timeoutMs) {
            EXPECT_EQ(maxLen, MAX_RESP_BUFFER_SIZE);
            EXPECT_EQ(timeoutMs, kExpectedTimeoutMs);
            EXPECT_EQ(rxBuffer.size(), 0U);
            return IpcResult::Timeout;
        }));
    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    // Arrange/Given
    // IPC is ready and receive is configured to time out.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    EXPECT_EQ(ipc_impl::g_ipc_ready.load(std::memory_order_acquire), true);
}

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ2A2_BV2_ReceiveFailureReturnsWithoutDispatch)
{
    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, _, _))
        .WillOnce(Invoke([&](std::vector<std::uint8_t>& rxBuffer, std::size_t maxLen, std::int32_t timeoutMs) {
            EXPECT_EQ(maxLen, MAX_RESP_BUFFER_SIZE);
            EXPECT_EQ(timeoutMs, kExpectedTimeoutMs);
            EXPECT_EQ(rxBuffer.size(), 0U);
            return IpcResult::NotOk;
        }));
    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    // Arrange/Given
    // IPC is ready and receive is configured to fail.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    EXPECT_EQ(ipc_impl::g_ipc_ready.load(std::memory_order_acquire), true);
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Handling of successful receive with empty payload.
/// (A2) No service dispatch when received buffer is empty.
///
/// BV: Boundary Values
/// [BV1]: ipc_receive_msg() returns IpcResult::Ok with empty vector.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Empty buffer after successful receive returns without IOCBI or RDBI dispatch.
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_BV1_EmptyBufferReturnsWithoutDispatch)
{
    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, _, _))
        .WillOnce(Invoke([&](std::vector<std::uint8_t>& rxBuffer, std::size_t maxLen, std::int32_t timeoutMs) {
            EXPECT_EQ(maxLen, MAX_RESP_BUFFER_SIZE);
            EXPECT_EQ(timeoutMs, kExpectedTimeoutMs);
            rxBuffer.clear();
            return IpcResult::Ok;
        }));
    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    // Arrange/Given
    // IPC is ready and receive returns Ok with an empty payload.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    EXPECT_EQ(ipc_impl::g_ipc_ready.load(std::memory_order_acquire), true);
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Dispatch to IOCBIHandler_main() for service 0x2F.
/// (A2) Forwarded payload integrity for 0x2F service.
///
/// BV: Boundary Values
/// [BV1]: Service identifier 0x2F.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Service 0x2F dispatches only to IOCBIHandler_main().
/// [EQ2A2]: Received payload is forwarded unchanged to IOCBIHandler_main().
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_EQ2A2_BV1_Service2FDispatchesToIOCBIHandler)
{
    const std::vector<std::uint8_t> rxBuffer{0x2FU, 0xF1U, 0xEEU, 0x01U, 0x00U, 0x01U};

    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, _, _))
        .WillOnce(Invoke([&](std::vector<std::uint8_t>& receivedBuffer, std::size_t maxLen, std::int32_t timeoutMs) {
            EXPECT_EQ(maxLen, MAX_RESP_BUFFER_SIZE);
            EXPECT_EQ(timeoutMs, kExpectedTimeoutMs);
            receivedBuffer = rxBuffer;
            return IpcResult::Ok;
        }));

    EXPECT_CALL(mockObj, IOCBIHandlerMain(_))
        .WillOnce(Invoke([&](const std::vector<std::uint8_t>& receivedBuffer) {
            EXPECT_EQ(receivedBuffer, rxBuffer);
        }));

    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    // Arrange/Given
    // IPC is ready and receive returns a frame with 0x2F service identifier.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    EXPECT_EQ(ipc_impl::g_ipc_ready.load(std::memory_order_acquire), true);
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Dispatch to RDBIHandler_main() for service 0x22.
/// (A2) Forwarded payload integrity for 0x22 service.
///
/// BV: Boundary Values
/// [BV1]: Service identifier 0x22.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Service 0x22 dispatches only to RDBIHandler_main().
/// [EQ2A2]: Received payload is forwarded unchanged to RDBIHandler_main().
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_EQ2A2_BV1_Service22DispatchesToRDBIHandler)
{
    const std::vector<std::uint8_t> rxBuffer{0x22U, 0xF1U, 0xEEU};

    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, _, _))
        .WillOnce(Invoke([&](std::vector<std::uint8_t>& receivedBuffer, std::size_t maxLen, std::int32_t timeoutMs) {
            EXPECT_EQ(maxLen, MAX_RESP_BUFFER_SIZE);
            EXPECT_EQ(timeoutMs, kExpectedTimeoutMs);
            receivedBuffer = rxBuffer;
            return IpcResult::Ok;
        }));

    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);

    EXPECT_CALL(mockObj, RDBIHandlerMain(_))
        .WillOnce(Invoke([&](const std::vector<std::uint8_t>& receivedBuffer) {
            EXPECT_EQ(receivedBuffer, rxBuffer);
        }));

    // Arrange/Given
    // IPC is ready and receive returns a frame with 0x22 service identifier.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    EXPECT_EQ(ipc_impl::g_ipc_ready.load(std::memory_order_acquire), true);
}

/// UNIT_TEST_SPECIFICATION{
/// ProcessIncomingMcuMessage()
///
/// A: Aspects/variables being tested
/// (A1) Default switch path for unsupported service identifiers.
/// (A2) No handler dispatch for unsupported service identifiers.
///
/// BV: Boundary Values
/// [BV1]: Unsupported service identifier.
///
/// EQ: Equivalence class scenario
/// [EQ1A1]: Unsupported service ID dispatches to no handler.
/// }

TEST_F(DiagAppMcuGenericReceiverTest, ProcessIncomingMcuMessage_EQ1A1_BV1_UnsupportedServiceDoesNotDispatch)
{
    const std::vector<std::uint8_t> rxBuffer{0x31U, 0xAAU, 0xBBU};

    ipc_impl::g_ipc_ready.store(true, std::memory_order_release);

    EXPECT_CALL(mockObj, IpcReceiveMsg(_, _, _))
        .WillOnce(Invoke([&](std::vector<std::uint8_t>& receivedBuffer, std::size_t maxLen, std::int32_t timeoutMs) {
            EXPECT_EQ(maxLen, MAX_RESP_BUFFER_SIZE);
            EXPECT_EQ(timeoutMs, kExpectedTimeoutMs);
            receivedBuffer = rxBuffer;
            return IpcResult::Ok;
        }));

    EXPECT_CALL(mockObj, IOCBIHandlerMain(_)).Times(0);
    EXPECT_CALL(mockObj, RDBIHandlerMain(_)).Times(0);

    // Arrange/Given
    // IPC is ready and receive returns a frame with an unsupported service identifier.

    // Act/When
    ProcessIncomingMcuMessage();

    // Assert/Then
    EXPECT_EQ(ipc_impl::g_ipc_ready.load(std::memory_order_acquire), true);
}

} // namespace diagapp