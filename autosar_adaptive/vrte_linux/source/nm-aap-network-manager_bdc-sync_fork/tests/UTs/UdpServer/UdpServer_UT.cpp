#define protected public
#include "Stubs/UdpInterface.h"
#undef protected
#include <UdpServer.h>
#include <chrono>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <thread>

using ::testing::_;
using ::testing::Return;
using namespace nm;

namespace nm
{
std::atomic<bool> s_killSwitch{false};
} // namespace nm
int socket_return = 0;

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

TEST_F(CUdpServerTest, socket_unsuccessfulSetSocketOp)
{
    socket_return = -5;
    CUdpServer srv(cfg, msg);
    EXPECT_EQ(errno, 2); // unsuccessfulSetSocketOp
}

TEST_F(CUdpServerTest, socket_unsuccessfulBindNameToSocket)
{
    // successful creation of endpoint but unsuccessful bind a name to socket

    socket_return = -2;
    CUdpServer srv(cfg, msg);
    EXPECT_EQ(errno, 3); // unsuccessfulBind
}

TEST_F(CUdpServerTest, socket_successfulBindNameToSocket)
{
    socket_return = 0;
    CUdpServer srv(cfg, msg);
    EXPECT_EQ(srv.m_socketStatus, 0);
}

TEST_F(CUdpServerTest, receivingThread_shallBufferMessageIfMessageReceived)
{
    socket_return = 0;
    s_killSwitch  = false;
    ara::core::Array<uint8_t, UDPNM_PDU_LENGTH_MAX> expectData;
    expectData.fill(0);
    expectData[0] = 1;

    EXPECT_CALL(msg, onMessageReceived(expectData, 1U)).Times(1);
    std::thread newThread([this]() {
        CUdpServer srv(cfg, msg);
        srv.receivingThread();
        result = errno;
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    s_killSwitch = true;
    newThread.join();
    EXPECT_EQ(result, 0); // success
}

TEST_F(CUdpServerTest, NoMessageIsReceived)
{
    socket_return = -4;
    s_killSwitch  = false;

    EXPECT_CALL(msg, onMessageReceived(_, _)).Times(0);
    std::thread newThread([this]() {
        CUdpServer srv(cfg, msg);
        srv.receivingThread();
        result = errno;
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    s_killSwitch = true;
    newThread.join();
    EXPECT_EQ(result, 4); // unsuccessRecvFrom
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
