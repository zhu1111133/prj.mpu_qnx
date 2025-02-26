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
using ::testing::AtLeast;
using ::testing::Return;

extern int socket_return;
extern std::vector<uint8_t> expect_message;

using namespace nm;

/// @defgroup CT_udp_RcvNmMsg_Tests udp RcvNmMsg tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CT_udp_RcvNmMsg
///     :id: TS_CT_udp_RcvNmMsg
///     :status: accepted
///     :tests: SC_NM_UDP
///     :tags: test_interface
///
///         **Test Design**
///             Tests that the receiving NM Message sequence in udp component is working correctly.
///
///         .. doxygengroup:: CT_udp_RcvNmMsg_Test_Cases
///             :project: VRTE
/// @endverbatim

namespace nm
{
std::mutex s_sendBufferMutex;
}

class CT_udp_RcvNmMsg : public testing::Test
{
public:
    CT_udp_RcvNmMsg()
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

/// @addtogroup CT_udp_RcvNmMsg_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The udp component receives NM Message.**
///
/// **Test Steps**
///     1. Call CUdpServer::receivingThread()
///     2. Return bigger than 0 and set received data array, when recvfrom() called
///
/// **Expected Result:**
///     | Step1: Called CNmMessage::getLength()
///     | Step2: Called the following methods(call order unchecked)
///     |  recvfrom() 
///     |  CNmMessage::onMessageReceived(correct received data and length)
///
/// @endverbatim
TEST_F(CT_udp_RcvNmMsg, ReceiveNmMsg)
{
    // Initialize
    clearConfig(config);
    socket_return = 1;

    nm_udp_serverCT = std::make_unique<CUdpServer>(config, message);
    EXPECT_TRUE(nm_udp_serverCT);
    EXPECT_TRUE(nm_udp_serverCT->initialize(config));

    /////////////////////////////////////////////////
    // Step1: Call CUdpServer::receivingThread()
    // Step2: Return bigger than 0 and set received data array, when recvfrom() called
    /////////////////////////////////////////////////
    size_t len = expect_message.size();
    ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> buf_message{0};
    for (size_t i=0; i<len; i++) {
        buf_message[i] = expect_message[i];
    }
    EXPECT_CALL(message, onMessageReceived(buf_message, static_cast<uint32_t>(len))).Times(AtLeast(5));
    EXPECT_CALL(message, getLength()).Times(1).WillOnce(Return(UDPNM_PDU_LENGTH_MAX));
    EXPECT_CALL(message, getBuffer()).Times(0);
    nm_udp_serverCT->startReceivingThread();

    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    EXPECT_LE(5, Called_socket_recvfrom);

    // Finalize
    clearMocks();
    nm_udp_serverCT->stopReceivingThread();

    nm_udp_serverCT.reset();
    EXPECT_FALSE(nm_udp_serverCT);
    EXPECT_EQ(1, Called_socket_close);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleMock(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    return ret;
}
