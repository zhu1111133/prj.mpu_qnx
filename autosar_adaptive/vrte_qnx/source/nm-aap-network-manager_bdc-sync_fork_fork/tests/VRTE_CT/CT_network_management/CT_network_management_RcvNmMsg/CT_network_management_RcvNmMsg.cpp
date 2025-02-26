#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <NmMain.h>
#include <NmChannelConfig.h>
#include <NmPartialStateMachineConfig.h>
#include <config_manager.h>
#include <nm_timer.h>
#include <mutex>
#include <memory>
#include <atomic>
#include <thread>
#include "MockFlags.h"
#include "NmConfigHandle.h"

using ::testing::_;
using ::testing::Return;

using namespace nm;

flatcfg::testing::Stub_Flatcfg* flatcfg::FlatCfg::m_Flatcfg = nullptr;

/// @defgroup CT_network_management_RcvNmMsg_Tests network_management RcvNmMsg tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CT_network_management_RcvNmMsg
///     :id: TS_CT_network_management_RcvNmMsg
///     :status: accepted
///     :tests: SC_NM_NETWORK_MANAGEMENT
///     :tags: test_interface
///
///         **Test Design**
///             Tests that the state transition sequence in network_management component by receiving NM Message is working correctly.
///
///         .. doxygengroup:: CT_network_management_RcvNmMsg_Test_Cases
///             :project: VRTE
/// @endverbatim

class CT_network_management_RcvNmMsg : public testing::Test
{
public:
    CT_network_management_RcvNmMsg()
    {
    }

    virtual void SetUp()
    {
        // clear Mocks
        clearMocks();

        // create target class object
        nm_mainCT = std::make_unique<CNmMain>();
        bStartNmMainCT = false;
        nm_config = std::make_unique<NmConfigHandle>();
        nm_config->AllNormalExpectCall();
    }
    virtual void TearDown()
    {
        nm_mainCT.reset();
        nm_config.reset();
    }

    std::unique_ptr<CNmMain> nm_mainCT{nullptr};
    bool bStartNmMainCT{false};
    std::unique_ptr<NmConfigHandle> nm_config{nullptr};
};

void activeKillSwitch(uint32_t mili)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(mili));
    s_killSwitch = true;
}

void mainLoopWork(CT_network_management_RcvNmMsg* test)
{
    test->bStartNmMainCT = true;
    test->nm_mainCT->mainLoop();
}

/// @addtogroup CT_network_management_RcvNmMsg_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The network_management component transition state by receiving NM Message.**
///
/// **Test Steps**
///     1. Call CConfigManager::loadConfigFile()
///     2. Call CNmMain::mainLoop()
///     3. Receive NM Message once
///     4. Wait 0.5s(means RepeatMessageTime expired without receiving NM message)
///
/// **Expected Result:**
///     | Step3: Called the following method with the following arguments(call order unchecked)
///     |  CSleepModeState::process(False,True)
///     |  CNetworkModeState::onEntry(False)
///     |  CNetworkModeState::process(False,False)
///     |  NetworkCurrentState::Update(kFullCom)
///     | Step4: Called the following method with the following arguments(call order unchecked)
///     |  CPrepareSleepModeState::onEntry(_)
///     |  CPrepareSleepModeState::process(False,False)
///     |  CSleepModeState::onEntry(_)
///     |  CSleepModeState::process(False,False)
///     |  NetworkCurrentState::Update(kNoCom)
///
/// @endverbatim
TEST_F(CT_network_management_RcvNmMsg, ReceiveNmMsg)
{
    /////////////////////////////////////////////////
    // Step1: Call CConfigManager::loadConfigFile()
    /////////////////////////////////////////////////
    EXPECT_TRUE(s_configManager.loadConfigFile());

    EXPECT_CALL(s_nmTimer, initialize(_)).Times(1);
    EXPECT_CALL(s_nmTimer, terminate()).Times(1);
    /////////////////////////////////////////////////
    // Step2: Call CNmMain::mainLoop()
    /////////////////////////////////////////////////
    std::thread mainLoop(mainLoopWork, this);
    while(!bStartNmMainCT)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    EXPECT_EQ(1, Called_CNmMessage_addNmMessageReceivedHandler);

    /////////////////////////////////////////////////
    // Step3: Receive NM Message once
    /////////////////////////////////////////////////
    Call_CNmMessage_onMessageReceived = 1;

    // Wait 0.5s
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    EXPECT_EQ(0x03, Called_CSleepModeState_process);
    EXPECT_EQ(0x01, Called_CNetworkModeState_onEntry);
    EXPECT_EQ(0x01, Called_CNetworkModeState_process);
    EXPECT_EQ(0x03, Called_NetworkCurrentState_Update);
    Called_CSleepModeState_process = 0;
    Called_NetworkCurrentState_Update = 0;
    Called_CSleepModeState_onEntry = 0;

    /////////////////////////////////////////////////
    // Step4: Wait 0.5s(means RepeatMessageTime expired without receiving NM message)
    /////////////////////////////////////////////////
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    EXPECT_EQ(1, Called_CPrepareSleepModeState_onEntry);
    EXPECT_EQ(0x01, Called_CPrepareSleepModeState_process);
    EXPECT_EQ(1, Called_CSleepModeState_onEntry);
    EXPECT_EQ(0x01, Called_CSleepModeState_process);
    EXPECT_EQ(0x01, Called_NetworkCurrentState_Update);

    activeKillSwitch(1000);
    mainLoop.join();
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
