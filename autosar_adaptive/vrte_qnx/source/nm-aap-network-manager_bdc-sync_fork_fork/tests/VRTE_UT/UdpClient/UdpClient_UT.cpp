#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define protected public
#include "Stubs/UdpInterface.h"
#undef protected
#define private public
#include <UdpClient.h>
#undef private
#include <chrono>
#include <thread>
#include <mutex>

using ::testing::_;
using ::testing::Return;
using ::testing::AtLeast;
using namespace nm;

namespace nm
{
std::mutex s_sendBufferMutex;
} // namespace nm
int socket_return = 0;
int count = 0;

class CUdpClientTest : public testing::Test
{
public:
    CUdpClientTest() : cfg{"192.168.111.10", //nmNetworkAddress
                           "192.168.111.20", //nmRemoteAddress
                           7700, // nmRemotePort
                           1 // nmNodeId
                           },
                           msg(cfg)
    {
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    CNmChannelConfig cfg;
    CNmMessage msg;
    int result;
    uint8_t m_buffer[UDPNM_PDU_LENGTH_MAX];
};

TEST_F(CUdpClientTest, initialize_socketIdSetIvalid)
{
    socket_return = -1;
    CUdpClient clt(cfg, msg);
    EXPECT_FALSE(clt.initialize(cfg));
}

TEST_F(CUdpClientTest, initialize_unsuccessfulSetSocketOpSoReuseaddr)
{
    socket_return = -5;
    count = 1;
    CUdpClient clt(cfg, msg);
    EXPECT_FALSE(clt.initialize(cfg));
    EXPECT_EQ(errno, 2); // unsuccessfulSetSocketOp
}

TEST_F(CUdpClientTest, initialize_unsuccessfulSetSocketOpIpMulticastTtl)
{
    socket_return = -5;
    count = 2;
    CUdpClient clt(cfg, msg);
    EXPECT_FALSE(clt.initialize(cfg));
    EXPECT_EQ(errno, 2); // unsuccessfulSetSocketOp
}

TEST_F(CUdpClientTest, initialize_unsuccessfulSetSocketOpIpMulticastLoop)
{
    socket_return = -5;
    count = 3;
    CUdpClient clt(cfg, msg);
    EXPECT_FALSE(clt.initialize(cfg));
    EXPECT_EQ(errno, 2); // unsuccessfulSetSocketOp
}

TEST_F(CUdpClientTest, initialize_unsuccessfulBindToSocket)
{
    socket_return = -2;
    CUdpClient clt(cfg, msg);
    EXPECT_FALSE(clt.initialize(cfg));
    EXPECT_EQ(errno, 3);
}

TEST_F(CUdpClientTest, initialize_successfulBindToSocket)
{
    socket_return = 0;
    CUdpClient clt(cfg, msg);
    EXPECT_TRUE(clt.initialize(cfg));
    EXPECT_EQ(clt.m_socketStatus, 0);
}

TEST_F(CUdpClientTest, startSendingThread_shallStartSendingThread)
{
    EXPECT_CALL(msg, getLength()).Times(2);
    EXPECT_CALL(msg, getBuffer()).Times(2);
    EXPECT_CALL(msg, onMessageSent()).Times(2);

    CUdpClient clt(cfg, msg);
    EXPECT_TRUE(clt.initialize(cfg));
    clt.startSendingThread();
    msg.requestSendNmMessage();
    msg.requestSendNmMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    clt.stopSendingThread();
}

TEST_F(CUdpClientTest, startSendingThread_shallDoNotCreateNewSendingThreadIfExecutedContinuously)
{
    CUdpClient clt(cfg, msg);
    EXPECT_TRUE(clt.initialize(cfg));
    clt.startSendingThread();
    std::thread* threadPtFirst = &clt.m_sendingThread;
    clt.startSendingThread();
    std::thread* threadPtSecond = &clt.m_sendingThread;
    EXPECT_TRUE(threadPtFirst == threadPtSecond);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    clt.stopSendingThread();
}

TEST_F(CUdpClientTest, onSendRequestReceived_shallSendNmMessage)
{
    EXPECT_CALL(msg, getLength()).Times(2);
    EXPECT_CALL(msg, getBuffer()).Times(2);
    EXPECT_CALL(msg, onMessageSent()).Times(2);

    CUdpClient clt(cfg, msg);
    EXPECT_TRUE(clt.initialize(cfg));
    clt.startSendingThread();
    clt.onSendRequestReceived();
    clt.onSendRequestReceived();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    clt.stopSendingThread();
}

TEST_F(CUdpClientTest, onSendRequestReceived_shallNotSendNmMessageIfRequestLimitIsExceeded)
{
    EXPECT_CALL(msg, getLength()).Times(0);
    EXPECT_CALL(msg, getBuffer()).Times(0);
    EXPECT_CALL(msg, onMessageSent()).Times(0);

    CUdpClient clt(cfg, msg);
    EXPECT_TRUE(clt.initialize(cfg));
    clt.startSendingThread();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    // Set the maximum value for requestsCount
    {
        std::unique_lock<std::mutex> lk(clt.m_requestMutex);
        clt.m_sendRequestCounts = std::numeric_limits<uint32_t>::max();
    }
    msg.requestSendNmMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    clt.stopSendingThread();
}

TEST_F(CUdpClientTest, onSendRequestReceived_shallSendNmMessageIfRequestLimitIsNotExceeded)
{
    EXPECT_CALL(msg, getLength()).Times(AtLeast(1));
    EXPECT_CALL(msg, getBuffer()).Times(AtLeast(1));
    EXPECT_CALL(msg, onMessageSent()).Times(AtLeast(1));

    CUdpClient clt(cfg, msg);
    EXPECT_TRUE(clt.initialize(cfg));
    clt.startSendingThread();
    // Set the maximum value for requestsCount - 1
    {
        std::unique_lock<std::mutex> lk(clt.m_requestMutex);
        clt.m_sendRequestCounts = std::numeric_limits<uint32_t>::max() - 1;
    }
    msg.requestSendNmMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    clt.stopSendingThread();
}

TEST_F(CUdpClientTest, stopSendingThread_shallStopSendingThread)
{
    EXPECT_CALL(msg, getLength()).Times(0);
    EXPECT_CALL(msg, getBuffer()).Times(0);
    EXPECT_CALL(msg, onMessageSent()).Times(0);

    CUdpClient clt(cfg, msg);
    EXPECT_TRUE(clt.initialize(cfg));
    clt.startSendingThread();
    clt.stopSendingThread();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    msg.requestSendNmMessage();
}

TEST_F(CUdpClientTest, stopSendingThread_shallDoNothingIfExecutedContinuously)
{
    CUdpClient clt(cfg, msg);
    EXPECT_TRUE(clt.initialize(cfg));
    clt.startSendingThread();
    // Set non-zero value to requestsCount.
    {
        std::unique_lock<std::mutex> lk(clt.m_requestMutex);
        clt.m_sendRequestCounts = 1U;
    }
    clt.stopSendingThread();
    // Expect the requestsCounts to be cleared to zero when stopSendingThread is called.
    EXPECT_TRUE(clt.m_sendRequestCounts == 0U);

    // Set non-zero value to requestsCount again.
    {
        std::unique_lock<std::mutex> lk(clt.m_requestMutex);
        clt.m_sendRequestCounts = 1U;
    }
    clt.stopSendingThread();
    // Expect to do nothing if stopSendingThread is called continuously
    EXPECT_TRUE(clt.m_sendRequestCounts != 0U);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
