#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <nm_timer.h>
#include <NetworkModeState.h>
#include <PrepareSleepModeState.h>
#include <SleepModeState.h>
#include <mutex>
#include <memory>
#include "MockFlags.h"
#include <chrono>

using ::testing::_;
using ::testing::Return;

using namespace nm;

/// @defgroup CT_states_FullComNoCom_Tests states FullComNoCom tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CT_states_FullComNoCom
///     :id: TS_CT_states_FullComNoCom
///     :status: accepted
///     :tests: SC_NM_STATES
///     :tags: test_interface
///
///         **Test Design**
///             Tests that the state transition sequence in states component by changing NetworkRequestedState is working correctly.
///
///         .. doxygengroup:: CT_states_FullComNoCom_Test_Cases
///             :project: VRTE
/// @endverbatim

namespace nm
{
// target
extern CNmTimer s_nmTimer;
}

class CT_states_FullComNoCom : public testing::Test
{
public:
    CT_states_FullComNoCom()
    {
        // clear Mocks
        clearMocks();
        clearConfig(config);
        setConfig(config);
        waitBusSleepPeriod = config.m_nmWaitBusSleepTime;
        s_nmTimer.initialize();
    }

    virtual void SetUp()
    {
        nm_statesCT.push_back(std::make_shared<CSleepModeState>());
        nm_statesCT.push_back(std::make_shared<CPrepareSleepModeState>(waitBusSleepPeriod));
        nm_statesCT.push_back(std::make_shared<CNetworkModeState>(config, message));
        // Callback function for restarting NetworkTimer when NMMessage is sent.
        message.registerOnNmMessageSentCallback([this]()
        {
            nm_statesCT[2]->onNmMessageSent();
        });
    }
    virtual void TearDown()
    {
        message.unregisterOnNmMessageSentCallback();
        nm_statesCT.clear();
        s_nmTimer.terminate();
    }

    // target
    std::vector<std::shared_ptr<CState>> nm_statesCT;
    CNmChannelConfig config;
    CNmMessage message;
    double waitBusSleepPeriod{0.0};
};

/// @addtogroup CT_states_FullComNoCom_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The states component transition state by receiving NetworkRequested kFullCom/kNoCom.**
///
/// **Test Steps**
///     1. Call methods to initialize instances CSleepModeState, CNetworkModeState, CPrepareSleepModeState that is all interface of states component
///     2. Call CSleepModeState::onEntry(False) ->BusSleepMode
///     3. Call CSleepModeState::process(False, False)
///     4. Call CSleepModeState::process(True, False)(means receiving NetworkRequested kFullCom)
///     5. Call CNetworkModeState::onEntry(True) BusSleepMode->NetworkMode
///     6. Call CNetworkModeState::process(True, False) for half time of RepeatMessageTime(means keeping NetworkRequested kFullCom, and not receiving NM Message)
///     7. Call CNetworkModeState::process(False, False)(means receiving NetworkRequested kNoCom)
///     8. Continue calling CNetworkModeState::process(False, False) until return ENetworkMode::prepareBusSleep
///     9. Call CPrepareSleepModeState::onEntry(False) NetworkMode->prepareBusSleepMode
///     10. Continue calling CPrepareSleepModeState::process(False, False) until return ENetworkMode::busSleep
///     11. Call CSleepModeState::onEntry(False) PrepareBusSleepMode->BusSleepMode
///     12. Call methods to terminate instances CSleepModeState, CNetworkModeState, CPrepareSleepModeState that is all interface of states component
///
/// **Expected Result:**
///     | Step2: Returned ENetworkMode::busSleep
///     | Step3: Returned ENetworkMode::busSleep
///     | Step4: Returned ENetworkMode::network
///     | Step5: Called CNmMessage::requestSendNmMessage()
///     |        Continue to be called until RepeatMessageTime expires
///     | Step5: Returned ENetworkMode::network
///     | Step6: Returned ENetworkMode::network
///     | Step7: Returned ENetworkMode::network
///     | Step8: Returned ENetworkMode::prepareBusSleep
///     |        NetworkTimeout expires as per set value
///     | Step9: Returned ENetworkMode::prepareBusSleep
///     | Step10: Returned ENetworkMode::busSleep
///     |         WaitBusSleepTime expires as per set value
///     | Step11: Returned ENetworkMode::busSleep
///
/// @endverbatim
TEST_F(CT_states_FullComNoCom, SetFullComNoCom)
{
    auto count = 0;
    ENetworkMode state = ENetworkMode::busSleep;

    /////////////////////////////////////////////////
    // Step1: Call methods to initialize instances CSleepModeState, CNetworkModeState, CPrepareSleepModeState that is all interface of states component
    /////////////////////////////////////////////////
    for (const auto& state : nm_statesCT)
    {
        EXPECT_NO_THROW(state->initialize());
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    /////////////////////////////////////////////////
    // Step2: Call CSleepModeState::onEntry(False) ->BusSleepMode
    /////////////////////////////////////////////////
    EXPECT_EQ(ENetworkMode::busSleep, nm_statesCT[0]->onEntry(false));

    /////////////////////////////////////////////////
    // Step3: Call CSleepModeState::process(False, False)
    /////////////////////////////////////////////////
    EXPECT_EQ(ENetworkMode::busSleep, nm_statesCT[0]->process(false, false));

    /////////////////////////////////////////////////
    // Step4: Call CSleepModeState::process(True, False)(means receiving NetworkRequested kFullCom)
    /////////////////////////////////////////////////
    EXPECT_EQ(ENetworkMode::network, nm_statesCT[0]->process(true, false));

    /////////////////////////////////////////////////
    // Step5: Call CNetworkModeState::onEntry(True) BusSleepMode->NetworkMode
    /////////////////////////////////////////////////
    EXPECT_EQ(ENetworkMode::network, nm_statesCT[2]->onEntry(true));

    /////////////////////////////////////////////////
    // Step6: Call CNetworkModeState::process(True, False) for half time of RepeatMessageTime(means keeping NetworkRequested kFullCom, and not receiving NM Message)
    // Step7: Call CNetworkModeState::process(False, False)(means receiving NetworkRequested kNoCom)
    /////////////////////////////////////////////////
    auto nmRepeatMessageTime = static_cast<int32_t>(round(config.m_nmRepeatMessageTime));
    for (count = 0; count < nmRepeatMessageTime; ++count)
    {
        if (count < nmRepeatMessageTime / 2)
        {
            EXPECT_EQ(ENetworkMode::network, nm_statesCT[2]->process(true, false));
        }
        else
        {
            EXPECT_EQ(ENetworkMode::network, nm_statesCT[2]->process(false, false));
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // RepeatMessageTime expired(RepeatMessageState->ReadySleepState)
    // '+1' is the first transmission when RepeatMessageState transitions
    EXPECT_EQ(Called_CNmMessage_requestSendNmMessage, nmRepeatMessageTime + 1);

    /////////////////////////////////////////////////
    // Step8: Continue calling CNetworkModeState::process(False, False) until return ENetworkMode::prepareBusSleep
    /////////////////////////////////////////////////
    auto networkTimeout = static_cast<int32_t>(round(config.m_nmNetworkTimeout));
    for (count = 0; count < 100; ++count)
    {
        state = nm_statesCT[2]->process(false, false);
        if (ENetworkMode::prepareBusSleep == state)
        {
            break;
        }
        EXPECT_EQ(ENetworkMode::network, state);
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    EXPECT_EQ(ENetworkMode::prepareBusSleep, state);
    // '((((nmRepeatMessageTime/networkTimeout)+1)*networkTimeout)-nmRepeatMessageTime)' is the time until networkTimeout expires.
    EXPECT_GE(count, ((((nmRepeatMessageTime/networkTimeout)+1)*networkTimeout)-nmRepeatMessageTime));

    /////////////////////////////////////////////////
    // Step9: Call CPrepareSleepModeState::onEntry(False) NetworkMode->prepareBusSleepMode
    /////////////////////////////////////////////////
    EXPECT_EQ(ENetworkMode::prepareBusSleep, nm_statesCT[1]->onEntry(false));

    /////////////////////////////////////////////////
    // Step10: Continue calling CPrepareSleepModeState::process(False, False) until return ENetworkMode::busSleep
    /////////////////////////////////////////////////
    auto waitBusSleepTime = round(config.m_nmWaitBusSleepTime);
    for (count = 0; count < 100; ++count)
    {
        state = nm_statesCT[1]->process(false, false);
        if (ENetworkMode::busSleep == state)
        {
            break;
        }
        EXPECT_EQ(ENetworkMode::prepareBusSleep, state);
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    EXPECT_EQ(ENetworkMode::busSleep, state);
    EXPECT_GE(count, waitBusSleepTime);

    /////////////////////////////////////////////////
    // Step11: Call CSleepModeState::onEntry(False) PrepareBusSleepMode->BusSleepMode
    /////////////////////////////////////////////////
    EXPECT_EQ(ENetworkMode::busSleep, nm_statesCT[0]->onEntry(false));

    /////////////////////////////////////////////////
    // Step12: Call methods to terminate instances CSleepModeState, CNetworkModeState, CPrepareSleepModeState that is all interface of states component
    /////////////////////////////////////////////////
    for (const auto& state : nm_statesCT)
    {
        EXPECT_NO_THROW(state->terminate());
    }
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleMock(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    return ret;
}
