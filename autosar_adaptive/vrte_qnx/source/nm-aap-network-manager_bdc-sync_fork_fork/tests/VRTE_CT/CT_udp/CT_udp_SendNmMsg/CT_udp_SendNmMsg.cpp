#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <UdpServer.h>
#include <UdpClient.h>
#include <mutex>
#include <memory>
#include <atomic>
#include <chrono>
#include "MockFlags.h"

using ::testing::_;
using ::testing::Return;

extern int socket_return;

using namespace nm;

/// @defgroup CT_udp_SendNmMsg_Tests udp SendNmMsg tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CT_udp_SendNmMsg
///     :id: TS_CT_udp_SendNmMsg
///     :status: accepted
///     :tests: SC_NM_UDP
///     :tags: test_interface
///
///         **Test Design**
///             Tests that the sending NM Message sequence in udp component is working correctly.
///
///         .. doxygengroup:: CT_udp_SendNmMsg_Test_Cases
///             :project: VRTE
/// @endverbatim

namespace nm
{
std::mutex s_sendBufferMutex;
}

class CT_udp_SendNmMsg : public testing::Test
{
public:
    CT_udp_SendNmMsg()
    {
    }

    virtual void SetUp()
    {
        // clear Mocks
        clearMocks();
    }
    virtual void TearDown()
    {
    }

    // target
    std::unique_ptr<CUdpClient> nm_udp_clientCT{nullptr};
    std::unique_ptr<CUdpServer> nm_udp_serverCT{nullptr};

    CNmChannelConfig config;
    CNmMessage message;
};

/// @addtogroup CT_udp_SendNmMsg_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The udp component sends NM Message.**
///
/// **Test Steps**
///     1. Call CUdpClient::startSendingThread()
///     2. Call CUdpClient::onSendRequestReceived()
///     3. Return bigger than 0, when sendto() called
///        
/// **Expected Result:**
///     | Step1: Called CNmMessage::registerNmMessageSendRequestHandler()
///     | Step3: Called the following methods(call order unchecked)
///     |   CNmMessage::getBuffer()
///     |   CNmMessage::getLength()
///     |   sendto()
///     |   CNmMessage::onMessageSent()
///
/// @endverbatim
TEST_F(CT_udp_SendNmMsg, InitTerminate)
{
    // Initialize
    clearConfig(config);
    socket_return = 1;

    nm_udp_clientCT = std::make_unique<CUdpClient>(config, message);
    EXPECT_TRUE(nm_udp_clientCT);
    EXPECT_TRUE(nm_udp_clientCT->initialize(config));

    /////////////////////////////////////////////////
    // Step1: Call CUdpClient::startSendingThread()
    /////////////////////////////////////////////////
    EXPECT_CALL(message, registerNmMessageSendRequestHandler(_)).Times(1);
    nm_udp_clientCT->startSendingThread();

    /////////////////////////////////////////////////
    // Step2: Call CUdpClient::onSendRequestReceived()
    // Step3: Return bigger than 0, when sendto() called
    /////////////////////////////////////////////////
    EXPECT_CALL(message, getBuffer()).Times(1);
    EXPECT_CALL(message, getLength()).Times(1);
    EXPECT_CALL(message, onMessageSent()).Times(1);
    nm_udp_clientCT->onSendRequestReceived();

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    EXPECT_EQ(1, Called_socket_sendto);

    // Finalize
    clearMocks();
    EXPECT_CALL(message, unregisterNmMessageSendRequestHandler()).Times(1);
    nm_udp_clientCT->stopSendingThread();

    nm_udp_clientCT.reset();
    EXPECT_FALSE(nm_udp_clientCT);
    EXPECT_EQ(1, Called_socket_close);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleMock(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    return ret;
}
