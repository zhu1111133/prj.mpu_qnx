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
    nm_mainUT.mainLoop();
    kill_switch.join();
}

TEST_F(NmMainTest, createServiceInstanceIdStateMachineMap_shallRegisteredRequestedStateCallback)
{
    // Create config with the following settings.
    /*
    networkHandle1 (instanceId:1) -> Channel1 (192.168.1.11)
    networkHandle2 (instanceId:2) -> Channel2 (192.168.1.12)
    networkHandle3 (instanceId:3) -> Channel3 (192.168.1.13)
    networkHandle4 (instanceId:4) -> PN1 --> Channel1
                                         --> Channel2
    networkHandle5 (instanceId:5) -> PN2 --> Channel3
    */
    nm::CNmConfig nmConfig;
    // channel1
    nmConfig.m_nmChannelConfigs.emplace_back(
        std::make_shared<CNmChannelConfig>(CNmChannelConfig{
            "192.168.1.11", { 1U },{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}
        })
    );
    // channel2
    nmConfig.m_nmChannelConfigs.emplace_back(
        std::make_shared<CNmChannelConfig>(CNmChannelConfig{
            "192.168.1.12", { 1U },{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}
        })
    );
    // channel3
    nmConfig.m_nmChannelConfigs.emplace_back(
        std::make_shared<CNmChannelConfig>(CNmChannelConfig{
            "192.168.1.13", { 2U },{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}
        })
    );
    // PN1
    nmConfig.m_nmPnStateMachineConfigs.emplace_back(
        std::make_shared<CNmPartialStateMachineConfig>(CNmPartialStateMachineConfig{
            "PN1", 1U, { {"192.168.1.11", true, 1U}, {"192.168.1.12", true, 2U} }, {}, {}
        })
    );
    // PN2
    nmConfig.m_nmPnStateMachineConfigs.emplace_back(
        std::make_shared<CNmPartialStateMachineConfig>(CNmPartialStateMachineConfig{
            "PN2", 2U, { {"192.168.1.13", true, 3U} }, {}, {}
        })
    );
    // instance1 (networkHandle1)
    nmConfig.m_nmNetworkHandleConfigs.emplace_back(
        std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{ 1U, {}, { {"192.168.1.11"} } })
    );
    // instance2 (networkHandle2)
    nmConfig.m_nmNetworkHandleConfigs.emplace_back(
        std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{ 2U, {}, { {"192.168.1.12"} } })
    );
    // instance3 (networkHandle3)
    nmConfig.m_nmNetworkHandleConfigs.emplace_back(
        std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{ 3U, {}, { {"192.168.1.13"} } })
    );
    // instance4 (networkHandle4)
    nmConfig.m_nmNetworkHandleConfigs.emplace_back(
        std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{ 4U, { {"PN1"} }, {} })
    );
    // instance5 (networkHandle5)
    nmConfig.m_nmNetworkHandleConfigs.emplace_back(
        std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{ 5U, { {"PN2"} }, {} })
    );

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
    // Create config with the following settings.
    /*
    Channel1 (192.168.1.11)
    Channel2 (192.168.1.12)
    */
    nm::CNmConfig nmConfig;
    // channel1
    nmConfig.m_nmChannelConfigs.emplace_back(
        std::make_shared<CNmChannelConfig>(CNmChannelConfig{
            "192.168.1.11", { 1U },{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}
        })
    );
    // channel2
    nmConfig.m_nmChannelConfigs.emplace_back(
        std::make_shared<CNmChannelConfig>(CNmChannelConfig{
            "192.168.1.12", { 1U },{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}
        })
    );
    nm_mainUT.startUdpCommunication(nmConfig);

    for(const auto& udpClient : nm_mainUT.m_udpClients)
    {
        EXPECT_TRUE(udpClient->m_isRunning);
    }

    activeKillSwitch();
    nm_mainUT.stopUdpCommunication();
}

TEST_F(NmMainTest, stopUdpCommunication_shallStopUdpThread)
{
    // Create config with the following settings.
    /*
    Channel1 (192.168.1.11)
    Channel2 (192.168.1.12)
    */
    nm::CNmConfig nmConfig;
    // channel1
    nmConfig.m_nmChannelConfigs.emplace_back(
        std::make_shared<CNmChannelConfig>(CNmChannelConfig{
            "192.168.1.11", { 1U },{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}
        })
    );
    // channel2
    nmConfig.m_nmChannelConfigs.emplace_back(
        std::make_shared<CNmChannelConfig>(CNmChannelConfig{
            "192.168.1.12", { 1U },{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}
        })
    );
    nm_mainUT.startUdpCommunication(nmConfig);

    activeKillSwitch();
    nm_mainUT.stopUdpCommunication();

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
