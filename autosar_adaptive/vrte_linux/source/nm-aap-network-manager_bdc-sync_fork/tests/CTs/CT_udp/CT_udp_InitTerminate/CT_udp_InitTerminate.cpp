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

///
/// @defgroup CT_udp_InitTerminate_Tests udp InitTerminate tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CT_udp_InitTerminate
///     :id: TS_CT_udp_InitTerminate
///     :status: accepted
///     :tests: SC_NM_UDP
///
///         **Test Design**
///             Tests that the initialize and terminate sequence in udp component is working correctly.
///
///         .. doxygengroup:: CT_udp_InitTerminate_Test_Cases
///             :project: VRTE
/// @endverbatim

namespace nm
{
std::mutex s_sendBufferMutex;
}

class CT_udp_InitTerminate : public testing::Test
{
public:
    CT_udp_InitTerminate()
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

///
/// @addtogroup CT_udp_InitTerminate_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The udp component initialized and terminated.**
///
/// **Test Steps**
///     1. Create CUdpClient and CUdpServer instance that is all of udp component
///     2. Call to start thread methods for each instance
///     3. Change s_killSwitch to true(means stop CUdpServer::receivingThread())
///     4. Call CUdpClient::stopSendingThread()
///     5. Delete CUdpClient and CUdpServer instance
///
/// **Expected Result:**
///     | Step1: Called the following method with following times(call order unchecked)
///     |  socket() twice
///     |  setsockopt() 7 times
///     |  bind() twice
///     | Step2: Called the following method with following times(call order unchecked)
///     |  CNmMessage::registerNmMessageSendRequestHandler() once
///     |  CNmMessage::getLength() once
///     |  recvfrom() over 5 times
///     |  sendto() 0 times
///     | Step3: receivingThread join() returned without freeze
///     | Step4: Returned without freeze
///     | Step4: Called CNmMessage::unregisterNmMessageSendRequestHandler() once
///     | Step5: Called shutdown() twice
///
/// @endverbatim
TEST_F(CT_udp_InitTerminate, InitTerminate)
{
    clearConfig(config);
    socket_return = -1;

    EXPECT_CALL(message, getBuffer).Times(0);
    EXPECT_CALL(message, onMessageReceived(_,_)).Times(0);
    EXPECT_CALL(message, onMessageSent()).Times(0);

    /////////////////////////////////////////////////
    // Step1: Create CUdpClient and CUdpServer instance that is all of udp component
    /////////////////////////////////////////////////
    nm_udp_clientCT = std::make_unique<CUdpClient>(config, message);
    EXPECT_TRUE(nm_udp_clientCT);
    nm_udp_serverCT = std::make_unique<CUdpServer>(config, message);
    EXPECT_TRUE(nm_udp_serverCT);

    EXPECT_EQ(2, Called_socket_socket);
    EXPECT_EQ(7, Called_socket_setsockopt);
    EXPECT_EQ(2, Called_socket_bind);

    /////////////////////////////////////////////////
    // Step2: Call to start thread methods for each instance
    /////////////////////////////////////////////////
    EXPECT_CALL(message, registerNmMessageSendRequestHandler(_)).Times(1);
    EXPECT_CALL(message, getLength()).WillOnce(Return(2));
    nm_udp_clientCT->startSendingThread();
    std::thread receiving([this](){
        nm_udp_serverCT->receivingThread();
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    EXPECT_LE(5, Called_socket_recvfrom);
    EXPECT_EQ(0, Called_socket_sendto);

    clearMocks();

    /////////////////////////////////////////////////
    // Step3: Change s_killSwitch to true(means stop CUdpServer::receivingThread())
    /////////////////////////////////////////////////
    s_killSwitch = true;
    receiving.join();

    /////////////////////////////////////////////////
    // Step4: Call CUdpClient::stopSendingThread()
    /////////////////////////////////////////////////
    EXPECT_CALL(message, unregisterNmMessageSendRequestHandler()).Times(1);
    nm_udp_clientCT->stopSendingThread();

    /////////////////////////////////////////////////
    // Step5: Delete CUdpClient and CUdpServer instance
    /////////////////////////////////////////////////
    nm_udp_serverCT.reset();
    nm_udp_clientCT.reset();
    EXPECT_FALSE(nm_udp_serverCT);
    EXPECT_FALSE(nm_udp_clientCT);

    EXPECT_EQ(2, Called_socket_shutdown);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleMock(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    return ret;
}
