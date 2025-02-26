#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "Stubs/NmConfig.h"
#include "Stubs/nm_timer.h"
#define private public
#include <NmMain.h>
#undef public
#include "Stubs/NmPnStateMachine.h"
#include "Stubs/NmChannel.h"
#include "Stubs/NmMessage.h"
#include "Stubs/NmSkeletonImp.h"
#include "Stubs/NmNetworkHandleStateProvider.h"
#include <NmChannelConfig.h>
#include <NmPartialStateMachineConfig.h>
#include <mutex>
#include <memory>
#include <atomic>
#include <thread>

using ::testing::_;
using ::testing::Return;

using namespace nm;

bool CNmSkeletonImp::initFlg = false;
bool CUdpServer::initFlg = false;
bool CUdpClient::initFlg = false;

namespace nm
{
std::atomic<bool> s_killSwitch;
CNmTimer s_nmTimer;
} // namespace nm

class NmMainTest : public testing::Test
{
public:
    NmMainTest() : nm_mainUT{}
    {
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    CNmMain nm_mainUT;
};

void activeKillSwitch()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    s_killSwitch = true;
}

TEST_F(NmMainTest, mainLoop)
{
    EXPECT_CALL(s_nmTimer, initialize(DEFAULT_INVOKER_COUNT)).Times(1);
    EXPECT_CALL(s_nmTimer, terminate()).Times(1);
    std::thread kill_switch(activeKillSwitch);
    CNmSkeletonImp::initFlg = true;
    CUdpServer::initFlg = true;
    CUdpClient::initFlg = true;
    nm_mainUT.mainLoop();
    kill_switch.join();
}

TEST_F(NmMainTest, mainLoop_shallSkeletonInitializeFailed)
{
    EXPECT_CALL(s_nmTimer, initialize(DEFAULT_INVOKER_COUNT)).Times(1);
    EXPECT_CALL(s_nmTimer, terminate()).Times(1);
    std::thread kill_switch(activeKillSwitch);
    CNmSkeletonImp::initFlg = false;
    CUdpServer::initFlg = true;
    CUdpClient::initFlg = true;
    nm_mainUT.mainLoop();
    kill_switch.join();
}

TEST_F(NmMainTest, mainLoop_shallStartUdpCommunicationFailed)
{
    EXPECT_CALL(s_nmTimer, initialize(DEFAULT_INVOKER_COUNT)).Times(1);
    EXPECT_CALL(s_nmTimer, terminate()).Times(1);
    std::thread kill_switch(activeKillSwitch);
    CNmSkeletonImp::initFlg = true;
    CUdpServer::initFlg = false;
    CUdpClient::initFlg = false;
    nm_mainUT.mainLoop();
    kill_switch.join();
}

TEST_F(NmMainTest, createServiceInstanceIdStateMachineMap_shallRegisteredRequestedStateCallback)
{
    nm::CNmConfig nmConfig;
    auto instanceIdSMMap = nm_mainUT.createServiceInstanceIdStateMachineMap(nmConfig);

    std::shared_ptr<CNmChannel> channel1 = std::dynamic_pointer_cast<CNmChannel>((instanceIdSMMap[1U])[0]);
    std::shared_ptr<CNmChannel> channel2 = std::dynamic_pointer_cast<CNmChannel>((instanceIdSMMap[2U])[0]);
    std::shared_ptr<CNmChannel> channel3 = std::dynamic_pointer_cast<CNmChannel>((instanceIdSMMap[3U])[0]);
    std::shared_ptr<CNmPnStateMachine> pn1 = std::dynamic_pointer_cast<CNmPnStateMachine>((instanceIdSMMap[4U])[0]);
    std::shared_ptr<CNmPnStateMachine> pn2 = std::dynamic_pointer_cast<CNmPnStateMachine>((instanceIdSMMap[5U])[0]);

    EXPECT_FALSE(channel1->m_requestedState);
    EXPECT_FALSE(channel2->m_requestedState);
    EXPECT_FALSE(channel3->m_requestedState);

    pn1->notifyRequestedStateUpdated(true);
    EXPECT_TRUE(channel1->m_requestedState);
    EXPECT_TRUE(channel2->m_requestedState);
    EXPECT_FALSE(channel3->m_requestedState);

    pn2->notifyRequestedStateUpdated(true);
    EXPECT_TRUE(channel3->m_requestedState);
}

TEST_F(NmMainTest, startUdpCommunication_shallStartUdpThread)
{
    nm::CNmConfig nmConfig;
    CUdpServer::initFlg = true;
    CUdpClient::initFlg = true;
    EXPECT_TRUE(nm_mainUT.startUdpCommunication(nmConfig));
    EXPECT_EQ(nm_mainUT.m_udpServers.size(), 3);
    EXPECT_EQ(nm_mainUT.m_udpClients.size(), 3);

    for(const auto& udpServer : nm_mainUT.m_udpServers)
    {
        EXPECT_TRUE(udpServer->m_isRunning);
    }

    for(const auto& udpClient : nm_mainUT.m_udpClients)
    {
        EXPECT_TRUE(udpClient->m_isRunning);
    }

    activeKillSwitch();
    nm_mainUT.stopUdpCommunication();
}

TEST_F(NmMainTest, startUdpCommunication_shallStartUdpThreadUdpServerInitializeFailed)
{
    nm::CNmConfig nmConfig;
    CUdpServer::initFlg = false;
    CUdpClient::initFlg = false;
    EXPECT_FALSE(nm_mainUT.startUdpCommunication(nmConfig));
    EXPECT_EQ(nm_mainUT.m_udpServers.size(), 0);
    EXPECT_EQ(nm_mainUT.m_udpClients.size(), 0);

    activeKillSwitch();
    nm_mainUT.stopUdpCommunication();
}

TEST_F(NmMainTest, startUdpCommunication_shallStartUdpThreadUdpClientInitializeFailed)
{
    nm::CNmConfig nmConfig;
    CUdpServer::initFlg = true;
    CUdpClient::initFlg = false;
    EXPECT_FALSE(nm_mainUT.startUdpCommunication(nmConfig));
    EXPECT_EQ(nm_mainUT.m_udpServers.size(), 1);
    EXPECT_EQ(nm_mainUT.m_udpClients.size(), 0);

    activeKillSwitch();
    nm_mainUT.stopUdpCommunication();
}

TEST_F(NmMainTest, stopUdpCommunication_shallStopUdpThread)
{
    nm::CNmConfig nmConfig;
    CUdpServer::initFlg = true;
    CUdpClient::initFlg = true;
    EXPECT_TRUE(nm_mainUT.startUdpCommunication(nmConfig));

    activeKillSwitch();
    nm_mainUT.stopUdpCommunication();

    for(const auto& udpServer : nm_mainUT.m_udpServers)
    {
        EXPECT_FALSE(udpServer->m_isRunning);
    }

    for(const auto& udpClient : nm_mainUT.m_udpClients)
    {
        EXPECT_FALSE(udpClient->m_isRunning);
    }
}

void cleanup()
{
    s_nmTimer.~CNmTimer();
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleMock(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    cleanup();
    return ret;
}
