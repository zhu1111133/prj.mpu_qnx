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

/// @defgroup CT_network_management_FullComNoCom_Tests network_management FullComNoCom tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CT_network_management_FullComNoCom
///     :id: TS_CT_network_management_FullComNoCom
///     :status: accepted
///     :tests: SC_NM_NETWORK_MANAGEMENT
///     :tags: test_interface
///
///         **Test Design**
///             Tests that the state transition sequence in network_management component by changing NetworkRequestedState is working correctly.
///
///         .. doxygengroup:: CT_network_management_FullComNoCom_Test_Cases
///             :project: VRTE
/// @endverbatim

class CT_network_management_FullComNoCom : public testing::Test
{
public:
    CT_network_management_FullComNoCom()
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

void mainLoopWork(CT_network_management_FullComNoCom* test)
{
    test->bStartNmMainCT = true;
    test->nm_mainCT->mainLoop();
}

/// @addtogroup CT_network_management_FullComNoCom_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The network_management component transition state by changing NetworkRequestedState.**
///
/// **Test Steps**
///     1. Call CConfigManager::loadConfigFile()
///     2. Call CNmMain::mainLoop()
///     3. Receive kFullCom request(CN:serviceInstanceId=1)
///     4. Receive kNoCom request(CN:serviceInstanceId=1)
///
/// **Expected Result:**
///     | Step3: Called the following method with the following arguments(call order unchecked)
///     |  CSleepModeState::process(True,False)
///     |  CNetworkModeState::onEntry(True)
///     |  CNetworkModeState::process(True,False)
///     |  NetworkCurrentState::Update(kFullCom)
///     | Step4: Called the following method with the following arguments(call order unchecked)
///     |  CPrepareSleepModeState::onEntry(_)
///     |  CPrepareSleepModeState::process(False,False)
///     |  CSleepModeState::onEntry(_)
///     |  CSleepModeState::process(False,False)
///     |  NetworkCurrentState::Update(kNoCom)
///
/// @endverbatim
TEST_F(CT_network_management_FullComNoCom, SetFullComAndNoCom)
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
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    EXPECT_EQ(1, Called_CSleepModeState_onEntry);

    /////////////////////////////////////////////////
    // Step3: Receive kFullCom request(CN:serviceInstanceId=1)
    /////////////////////////////////////////////////
    Call_NetworkRequestedState_kFullCom = 0x00000001 << 1;

    // Wait 1s
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    EXPECT_EQ(0x05, Called_CSleepModeState_process);
    EXPECT_EQ(0x03, Called_CNetworkModeState_onEntry);
    EXPECT_EQ(0x05, Called_CNetworkModeState_process);
    EXPECT_EQ(0x03, Called_NetworkCurrentState_Update);
    Called_NetworkCurrentState_Update = 0;
    Called_CSleepModeState_onEntry = 0;

    /////////////////////////////////////////////////
    // Step4: Receive kNoCom request(CN:serviceInstanceId=1)
    /////////////////////////////////////////////////
    Call_NetworkRequestedState_kNoCom = 0x00000001 << 1;

    // Wait 1s
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    Called_CNetworkModeState_process = 0;
    Called_CSleepModeState_process = 0;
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
