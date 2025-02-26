#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define protected public
#include "Stubs/UdpInterface.h"
#undef protected
#define private public
#include <UdpServer.h>
#undef private
#include <chrono>
#include <thread>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Return;
using namespace nm;

namespace nm
{
} // namespace nm
int socket_return = 0;
int count = 0;

class CUdpServerTest : public testing::Test
{
public:
    CUdpServerTest()
        : cfg{"192.168.111.10", // nmLocalAddress
              "192.168.111.20", // nmRemoteAddress
              7700,             // nmRemotePort
              1},               // nmNodeId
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
};

TEST_F(CUdpServerTest, initialize_socketIdSetIvalid)
{
    socket_return = -1;
    CUdpServer srv(cfg, msg);
    EXPECT_FALSE(srv.initialize(cfg));
}

TEST_F(CUdpServerTest, initialize_unsuccessfulSetSocketOpSoReuseaddr)
{
    socket_return = -5;
    count = 1;
    CUdpServer srv(cfg, msg);
    EXPECT_FALSE(srv.initialize(cfg));
    EXPECT_EQ(errno, 2); // unsuccessfulSetSocketOp
}

TEST_F(CUdpServerTest, initialize_unsuccessfulSetSocketOpIpMulticastLoop)
{
    socket_return = -5;
    count = 2;
    CUdpServer srv(cfg, msg);
    EXPECT_FALSE(srv.initialize(cfg));
    EXPECT_EQ(errno, 2); // unsuccessfulSetSocketOp
}

TEST_F(CUdpServerTest, initialize_unsuccessfulSetSocketOpIpAddMembership)
{
    socket_return = -5;
    count = 3;
    CUdpServer srv(cfg, msg);
    EXPECT_FALSE(srv.initialize(cfg));
    EXPECT_EQ(errno, 2); // unsuccessfulSetSocketOp
}

TEST_F(CUdpServerTest, initialize_unsuccessfulSetSocketOpSoRcvtimeo)
{
    socket_return = -5;
    count = 4;
    CUdpServer srv(cfg, msg);
    EXPECT_FALSE(srv.initialize(cfg));
    EXPECT_EQ(errno, 2); // unsuccessfulSetSocketOp
}

TEST_F(CUdpServerTest, initialize_unsuccessfulBindNameToSocket)
{
    // successful creation of endpoint but unsuccessful bind a name to socket

    socket_return = -2;
    CUdpServer srv(cfg, msg);
    EXPECT_FALSE(srv.initialize(cfg));
    EXPECT_EQ(errno, 3); // unsuccessfulBind
}

TEST_F(CUdpServerTest, initialize_successfulBindNameToSocket)
{
    socket_return = 0;
    CUdpServer srv(cfg, msg);
    EXPECT_TRUE(srv.initialize(cfg));
    EXPECT_EQ(srv.m_socketStatus, 0);
}

TEST_F(CUdpServerTest, receivingThread_shallBufferMessageIfMessageReceived)
{
    socket_return = 0;
    ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> expectData;
    expectData.fill(0);
    expectData[0] = 1;

    EXPECT_CALL(msg, onMessageReceived(expectData, 1U)).Times(AtLeast(1));
    CUdpServer srv(cfg, msg);
    EXPECT_TRUE(srv.initialize(cfg));
    srv.startReceivingThread();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    srv.stopReceivingThread();
}

TEST_F(CUdpServerTest, receivingThread_IgnoreLoopbackMessageIfMessageReceived)
{
    socket_return = -6;

    EXPECT_CALL(msg, onMessageReceived(_, _)).Times(0);
    CUdpServer srv(cfg, msg);
    EXPECT_TRUE(srv.initialize(cfg));
    srv.startReceivingThread();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    srv.stopReceivingThread();
}

TEST_F(CUdpServerTest, NoMessageIsReceived)
{
    socket_return = -4;

    EXPECT_CALL(msg, onMessageReceived(_, _)).Times(0);
    CUdpServer srv(cfg, msg);
    EXPECT_TRUE(srv.initialize(cfg));
    srv.startReceivingThread();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    srv.stopReceivingThread();
}

TEST_F(CUdpServerTest, startReceivingThread_shallDoNotCreateNewReceivingThreadIfExecutedContinuously)
{
    CUdpServer srv(cfg, msg);
    EXPECT_TRUE(srv.initialize(cfg));
    srv.startReceivingThread();
    std::thread* threadPtFirst = &srv.m_receivingThread;
    srv.startReceivingThread();
    std::thread* threadPtSecond = &srv.m_receivingThread;
    EXPECT_TRUE(threadPtFirst == threadPtSecond);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    srv.stopReceivingThread();
}

TEST_F(CUdpServerTest, stopReceivingThread_shallDoNothingIfExecutedContinuously)
{
    CUdpServer srv(cfg, msg);
    EXPECT_TRUE(srv.initialize(cfg));
    srv.startReceivingThread();
    EXPECT_TRUE(srv.m_isRunning);
    srv.stopReceivingThread();
    // Expect the m_isRunning to be cleared to false when stopReceivingThread is called.
    EXPECT_FALSE(srv.m_isRunning);

    srv.stopReceivingThread();
    EXPECT_FALSE(srv.m_isRunning);
}

TEST_F(CUdpServerTest, stopReceivingThread_shallDoNothingJoinable)
{
    CUdpServer srv(cfg, msg);
    srv.m_isRunning = true;
    srv.stopReceivingThread();
    EXPECT_FALSE(srv.m_isRunning);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
