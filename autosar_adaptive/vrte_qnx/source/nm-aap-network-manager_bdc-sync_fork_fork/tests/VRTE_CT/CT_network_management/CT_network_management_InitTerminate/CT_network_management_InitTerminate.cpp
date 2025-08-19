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

/// @defgroup CT_network_management_InitTerminate_Tests network_management InitTerminate tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CT_network_management_InitTerminate
///     :id: TS_CT_network_management_InitTerminate
///     :status: accepted
///     :tests: SC_NM_NETWORK_MANAGEMENT
///     :tags: test_interface
///
///         **Test Design**
///             Tests that the initialize and terminate sequence in network_management component is working correctly.
///
///         .. doxygengroup:: CT_network_management_InitTerminate_Test_Cases
///             :project: VRTE
/// @endverbatim

class CT_network_management_InitTerminate : public testing::Test
{
public:
    CT_network_management_InitTerminate()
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

/// @addtogroup CT_network_management_InitTerminate_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The network_management component initialized and terminated.**
///
/// **Test Steps**
///     1. Call CConfigManager::loadConfigFile()
///     2. Call CNmMain::mainLoop()
///     3. Wait 1000ms
///     4. Change s_killSwitch to true(means stop CNmMain::mainLoop())
///
/// **Expected Result:**
///     | Step1: Returned True
///     | Step3: Called the following method with the following arguments or following times(call order unchecked)
///     |  CNmTimer::initialize(DEFAULT_INVOKER_COUNT) once
///     |  CNmMessage::addNmMessageReceivedHandler() once
///     |  CNmMessage::addNmMessageSentHandler() once
///     |  NetworkRequestedState::RegisterSetHandler() 3 times
///     |  NetworkRequestedState::RegisterGetHandler() 3 times
///     |  NetworkCurrentState::RegisterGetHandler() 3 times
///     |  CNetworkModeState::initialize() once
///     |  CPrepareSleepModeState::initialize() once
///     |  CSleepModeState::initialize() once
///     |  CSleepModeState::onEntry() once
///     |  CSleepModeState::process() once
///     |  NetworkRequestedState::Update(kNoCom)
///     |  NetworkCurrentState::Update(kNoCom)
///     |  CUdpServer::initialize() once
///     |  CUdpServer::startReceivingThread() once
///     |  CUdpClient::initialize() once
///     |  CUdpClient::startSendingThread() once
///     | Step4: Called the following method with the following arguments or following times(call order unchecked)
///     |  CNetworkModeState::terminate() once
///     |  CPrepareSleepModeState::terminate() once
///     |  CSleepModeState::terminate() once
///     |  CNmMessage::removeNmMessageReceivedHandler() once
///     |  CNmMessage::removeNmMessageSentHandler() once
///     |  CUdpClient::stopSendingThread() once
///     |  CUdpServer::stopReceivingThread() once
///
/// @endverbatim
TEST_F(CT_network_management_InitTerminate, InitTerminate)
{
    /////////////////////////////////////////////////
    // Step1: Call CConfigManager::loadConfigFile()
    /////////////////////////////////////////////////
    EXPECT_TRUE(s_configManager.loadConfigFile());

    /////////////////////////////////////////////////
    // Step2: Call CNmMain::mainLoop()
    // Step3: Wait 1000ms
    // Step4: Change s_killSwitch to true(It means stop CNmMain::mainLoop())
    /////////////////////////////////////////////////
    std::thread kill_switch(activeKillSwitch, 1000);
    EXPECT_CALL(s_nmTimer, initialize(DEFAULT_INVOKER_COUNT)).Times(1);
    EXPECT_CALL(s_nmTimer, terminate()).Times(1);
    nm_mainCT->mainLoop();
    kill_switch.join();

    // Initialize
    EXPECT_EQ(1, Called_CNmMessage_addNmMessageReceivedHandler);
    EXPECT_EQ(1, Called_CNmMessage_addNmMessageSentHandler);
    EXPECT_EQ(3, Called_NetworkRequestedState_RegisterSetHandler);
    EXPECT_EQ(3, Called_NetworkRequestedState_RegisterGetHandler);
    EXPECT_EQ(3, Called_NetworkCurrentState_RegisterGetHandler);
    EXPECT_EQ(1, Called_CNetworkModeState_initialize);
    EXPECT_EQ(1, Called_CPrepareSleepModeState_initialize);
    EXPECT_EQ(1, Called_CSleepModeState_initialize);
    EXPECT_GE(1, Called_CSleepModeState_onEntry);
    EXPECT_GE(1, Called_CSleepModeState_process);
    EXPECT_EQ(0x01, Called_NetworkRequestedState_Update);
    EXPECT_EQ(0x01, Called_NetworkCurrentState_Update);
    EXPECT_EQ(1, Called_CUdpServer_initialize);
    EXPECT_EQ(1, Called_CUdpServer_startReceivingThread);
    EXPECT_EQ(1, Called_CUdpClient_initialize);
    EXPECT_EQ(1, Called_CUdpClient_startSendingThread);

    // Terminate
    EXPECT_EQ(1, Called_CNetworkModeState_terminate);
    EXPECT_EQ(1, Called_CPrepareSleepModeState_terminate);
    EXPECT_EQ(1, Called_CSleepModeState_terminate);
    EXPECT_EQ(1, Called_CNmMessage_removeNmMessageReceivedHandler);
    EXPECT_EQ(1, Called_CNmMessage_removeNmMessageSentHandler);
    EXPECT_EQ(1, Called_CUdpServer_stopReceivingThread);
    EXPECT_EQ(1, Called_CUdpClient_stopSendingThread);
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
