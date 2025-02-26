#include "NmChannel.h"
#include "Stubs/ModeFsm.h"
#include "Stubs/NetworkModeState.h"
#include "Stubs/NmChannelConfig.h"
#include "Stubs/PrepareSleepModeState.h"
#include "Stubs/SleepModeState.h"

#include <atomic>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <mutex>

using ::testing::_;
using ::testing::Return;
using ::testing::NotNull;
using ::testing::Ref;

using namespace nm;

namespace nm
{
std::atomic<bool> s_killSwitch{false};
std::mutex s_sentCallbackMutex;
std::mutex s_receivedCallbackMutex;
} // namespace nm

class CNmChannelUT : public CNmChannel
{
public:
    using CNmChannel::m_modeFsm;
    using CNmChannel::m_networkMode;
    using CNmChannel::m_prepareSleepMode;
    using CNmChannel::m_sleepMode;
    CNmChannelUT(const CNmChannelConfig& config, CNmMessage& msg) : CNmChannel(config, msg)
    {
    }
};

class NmChannelTest : public testing::Test
{
public:
    NmChannelTest()
        : config_channel{
            1.0,  // m_nmMsgCycleTime
            7.0,  // m_nmNetworkTimeout
            10.0, // m_nmRepeatMessageTime
            3.5,  // m_nmWaitBusSleepTime
            10,   // m_nmNodeId
            true, // m_hasNmNodeId
          },
          config_channel_NodeIdOFF{
            1.0,  // m_nmMsgCycleTime
            7.0,  // m_nmNetworkTimeout
            10.0, // m_nmRepeatMessageTime
            3.5,  // m_nmWaitBusSleepTime
            0,    // m_nmNodeId
            false, // m_hasNmNodeId
          },
          m_nmMessage(config_channel),
          nm_channel(config_channel, m_nmMessage),
          nm_channelNodeIdOFF(config_channel_NodeIdOFF, m_nmMessage),
          m_networkMode(&nm_channel.m_networkMode),
          m_prepareSleepMode(&nm_channel.m_prepareSleepMode),
          m_sleepMode(&nm_channel.m_sleepMode),
          m_modeFsm(&nm_channel.m_modeFsm),
          m_dummyMessage {
              {
                  false   // PNI bit
              },          // CBV Info
              {}          // requested pncIdentifier
          }
    {
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    CNmChannelConfig config_channel;
    CNmChannelConfig config_channel_NodeIdOFF;
    CNmMessage m_nmMessage;
    CNmChannelUT nm_channel;
    CNmChannelUT nm_channelNodeIdOFF;
    CNetworkModeState* m_networkMode;
    CPrepareSleepModeState* m_prepareSleepMode;
    CSleepModeState* m_sleepMode;
    CModeFsm* m_modeFsm;
    CNmMessageData m_dummyMessage;
};

TEST_F(NmChannelTest, initialize_shallAddMessageHandler)
{
    // Step 1: add message handler and modeFsm when calling initialize
    EXPECT_CALL(*m_modeFsm, initialize()).Times(1);
    EXPECT_CALL(m_nmMessage, addNmMessageReceivedHandler(NotNull())).Times(1);
    EXPECT_CALL(m_nmMessage, addNmMessageSentHandler(NotNull())).Times(1);
    nm_channel.initialize();
}

TEST_F(NmChannelTest, terminate_shallRemoveMessageHandler)
{
    // Step 1: remove message handler and modeFsm when calling terminate
    EXPECT_CALL(m_nmMessage, removeNmMessageReceivedHandler(NotNull())).Times(1);
    EXPECT_CALL(m_nmMessage, removeNmMessageSentHandler(NotNull())).Times(1);
    EXPECT_CALL(*m_modeFsm, terminate()).Times(1);
    nm_channel.terminate();
}

TEST_F(NmChannelTest, updateState_shallReturnNoComWhenCurrentModeIsInBusSleepMode)
{
    // Step 1: Initial State is noCom
    EXPECT_CALL(*m_modeFsm, process(false, false)).Times(1);
    EXPECT_CALL(*m_modeFsm, onNmMessageSent()).Times(0);
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::busSleep));
    ENmStateType channel_active = nm_channel.updateState();
    EXPECT_EQ(channel_active, ENmStateType::noCom);

    // Step 2: getCurrentState shall return noCom
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::busSleep));
    ENmStateType current_state = nm_channel.getCurrentState();
    EXPECT_EQ(current_state, ENmStateType::noCom);
}

TEST_F(NmChannelTest, updateState_shallReturnFullComWhenCurrentModeIsInNetwokModeOrPrepareBusSleepMode)
{
    // Step 1: If network is requested then state will be change from Bus-Sleep to Network.
    EXPECT_CALL(*m_modeFsm, process(true, false)).Times(1);
    EXPECT_CALL(*m_modeFsm, onNmMessageSent()).Times(0);
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::network));
    nm_channel.setRequestedState(ENmStateType::fullCom);
    ENmStateType channel_active = nm_channel.updateState();
    EXPECT_EQ(channel_active, ENmStateType::fullCom);

    // Step 2: getCurrentState shall return fullCom
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::network));
    ENmStateType current_state = nm_channel.getCurrentState();
    EXPECT_EQ(current_state, ENmStateType::fullCom);

    // Step 3: Keep requested state fullcom unless nocom is requested.
    EXPECT_CALL(*m_modeFsm, process(true, false)).Times(1);
    EXPECT_CALL(*m_modeFsm, onNmMessageSent()).Times(0);
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::network));
    channel_active = nm_channel.updateState();
    EXPECT_EQ(channel_active, ENmStateType::fullCom);

    // Step 4: Sending a NM message does not affect the state
    EXPECT_CALL(*m_modeFsm, process(true, false)).Times(1);
    EXPECT_CALL(*m_modeFsm, onNmMessageSent()).Times(1);
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::network));
    nm_channel.onNmMessageSent(m_dummyMessage);
    channel_active = nm_channel.updateState();
    EXPECT_EQ(channel_active, ENmStateType::fullCom);

    // Step 5: Don't keep message sent state
    EXPECT_CALL(*m_modeFsm, process(true, false)).Times(1);
    EXPECT_CALL(*m_modeFsm, onNmMessageSent()).Times(0);
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::network));
    channel_active = nm_channel.updateState();
    EXPECT_EQ(channel_active, ENmStateType::fullCom);

    // Step 6: If any messages appear then the State machine remains in this State.
    EXPECT_CALL(*m_modeFsm, process(false, true)).Times(1);
    EXPECT_CALL(*m_modeFsm, onNmMessageSent()).Times(0);
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::network));
    nm_channel.setRequestedState(ENmStateType::noCom);
    nm_channel.onNmMessageReceived(m_dummyMessage);
    channel_active = nm_channel.updateState();
    EXPECT_EQ(channel_active, ENmStateType::fullCom);

    // Step 7: Don't keep message received state
    EXPECT_CALL(*m_modeFsm, process(false, false)).Times(1);
    EXPECT_CALL(*m_modeFsm, onNmMessageSent()).Times(0);
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::network));
    channel_active = nm_channel.updateState();
    EXPECT_EQ(channel_active, ENmStateType::fullCom);

    // Step 8: If timer is expired in Network-State then the State will be changed
    // to prepareBusSleep and the state at that time is fullCom
    EXPECT_CALL(*m_modeFsm, process(false, false)).Times(1);
    EXPECT_CALL(*m_modeFsm, onNmMessageSent()).Times(0);
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::prepareBusSleep));
    channel_active = nm_channel.updateState();
    EXPECT_EQ(channel_active, ENmStateType::fullCom);

    // Step 9: If Wait Bus sleep timer is expired in PrepareBusSleep-State then the State will be changed
    // to busSleep and the state at that time is noCom
    EXPECT_CALL(*m_modeFsm, process(false, false)).Times(1);
    EXPECT_CALL(*m_modeFsm, onNmMessageSent()).Times(0);
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::busSleep));
    channel_active = nm_channel.updateState();
    EXPECT_EQ(channel_active, ENmStateType::noCom);

    // Step 10: getCurrentState shall return noCom
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::busSleep));
    current_state = nm_channel.getCurrentState();
    EXPECT_EQ(current_state, ENmStateType::noCom);
}

TEST_F(NmChannelTest, updateState_shallReturnFullComWhenMessageAppearWithoutNetworkIsNotRequested)
{
    // Step 1: If Nm mesage appeared in BusSleep-State then the State will be changed to network
    EXPECT_CALL(*m_modeFsm, process(false, true));
    EXPECT_CALL(*m_modeFsm, onNmMessageSent()).Times(0);
    EXPECT_CALL(*m_modeFsm, getCurrentMode()).WillOnce(Return(ENetworkMode::network));
    nm_channel.onNmMessageReceived(m_dummyMessage);
    ENmStateType channel_active = nm_channel.updateState();
    EXPECT_EQ(channel_active, ENmStateType::fullCom);
}

TEST_F(NmChannelTest, requestedStateUpdateCallback_shallCallOnRequestedStateUpdateCallback)
{
    EXPECT_CALL(*m_modeFsm, onNmPnRequestedStateUpdate(true));
    nm_channel.requestedStateUpdateCallback(true);

    EXPECT_CALL(*m_modeFsm, onNmPnRequestedStateUpdate(false));
    nm_channel.requestedStateUpdateCallback(false);
}

TEST_F(NmChannelTest, addNmMessageReceivedHandler_shallCallHandlerWhenNmMessageIsReceived)
{
    bool handler1IsCalled = false;
    bool handler2IsCalled = false;
    nm_channel.addNmMessageReceivedHandler(
        [&handler1IsCalled](const CNmMessageData&) -> void { handler1IsCalled = true; });
    nm_channel.addNmMessageReceivedHandler(
        [&handler2IsCalled](const CNmMessageData&) -> void { handler2IsCalled = true; });

    // Check that the handler is called when a NM message is received
    CNmMessageData nmMsg{{ true }, {} };
    nm_channel.onNmMessageReceived(nmMsg);
    EXPECT_TRUE(handler1IsCalled);
    EXPECT_TRUE(handler2IsCalled);
}

TEST_F(NmChannelTest, removeNmMessageReceivedHandler_shallNotCallHandlerAfterRemoveHandler)
{
    bool handler1IsCalled = false;
    bool handler2IsCalled = false;
    nm_channel.addNmMessageReceivedHandler(
        [&handler1IsCalled](const CNmMessageData&) -> void { handler1IsCalled = true; });
    nm_channel.addNmMessageReceivedHandler(
        [&handler2IsCalled](const CNmMessageData&) -> void { handler2IsCalled = true; });

    // remove handlers
    nm_channel.removeNmMessageReceivedHandler();

    // Check that no handler is called when a NM message is received.
    CNmMessageData nmMsg{{ true }, {} };
    nm_channel.onNmMessageReceived(nmMsg);
    EXPECT_FALSE(handler1IsCalled);
    EXPECT_FALSE(handler2IsCalled);
}

TEST_F(NmChannelTest, removeNmMessageReceivedHandler_shallNotCallHandlerAfterTerminated)
{
    bool handler1IsCalled = false;
    bool handler2IsCalled = false;
    nm_channel.addNmMessageReceivedHandler(
        [&handler1IsCalled](const CNmMessageData&) -> void { handler1IsCalled = true; });
    nm_channel.addNmMessageReceivedHandler(
        [&handler2IsCalled](const CNmMessageData&) -> void { handler2IsCalled = true; });

    // terminate
    nm_channel.terminate();

    // Check that no handler is called when a NM message is received.
    CNmMessageData nmMsg{{ true }, {} };
    nm_channel.onNmMessageReceived(nmMsg);
    EXPECT_FALSE(handler1IsCalled);
    EXPECT_FALSE(handler2IsCalled);
}

TEST_F(NmChannelTest, getLocalNodeIdentifier_shallReturnNodeIdIfNodeIdON)
{
    ara::core::Vector<uint8_t> identifiers{};
    nm_channel.getLocalNodeIdentifier(identifiers);

    EXPECT_EQ(identifiers.size(), 1U);
    EXPECT_EQ(identifiers[0], config_channel.m_nmNodeId);
}

TEST_F(NmChannelTest, getLocalNodeIdentifier_shallReturnNodeIdIfNodeIdOFF)
{
    ara::core::Vector<uint8_t> identifiers{};
    nm_channelNodeIdOFF.getLocalNodeIdentifier(identifiers);

    EXPECT_EQ(identifiers.size(), 0U);
}

// In the following section, test CNmMessageReceivedHandler class
class MockNmChannel : public CNmChannel
{
public:
    MockNmChannel(const CNmChannelConfig& config, CNmMessage& msg) : CNmChannel(config, msg)
    {
    }
    MOCK_METHOD1(onNmMessageReceived, void(const CNmMessageData&));
    MOCK_METHOD1(onNmMessageSent, void(const CNmMessageData&));
};

class CNmMessageReceivedHandlerUT : public CNmChannel::CNmMessageReceivedHandler
{
public:
    CNmMessageReceivedHandlerUT(MockNmChannel& channel) : CNmChannel::CNmMessageReceivedHandler(channel)
    {
    }
};

class NmMessageReceivedHandlerTest : public testing::Test
{
public:
    NmMessageReceivedHandlerTest()
        : config_channel{
            1.0, // m_nmMsgCycleTime
            7.0, // m_nmNetworkTimeout
            10.0, // m_nmRepeatMessageTime
            3.5, // m_nmWaitBusSleepTime
            10,   // m_nmNodeId
            true, // m_hasNmNodeId
          },
          m_nmMessage(config_channel),
          m_channel(config_channel, m_nmMessage),
          nm_receivedHandler(m_channel),
          m_dummyMessage {
              {
                  false   // PNI bit
              },          // CBV Info
              {}          // requested pncIdentifier
          }
    {
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    CNmChannelConfig config_channel;
    CNmMessage m_nmMessage;
    MockNmChannel m_channel;
    CNmMessageReceivedHandlerUT nm_receivedHandler;
    CNmMessageData m_dummyMessage;
};

TEST_F(NmMessageReceivedHandlerTest, onNotified_shallCallOnNmMessageReceivedOfChannel)
{
    EXPECT_CALL(m_channel, onNmMessageReceived(Ref(m_dummyMessage))).Times(1);
    nm_receivedHandler.onNotified(m_dummyMessage);
}


// In the following section, test CNmMessageSentHandler class
class CNmMessageSentHandlerUT : public CNmChannel::CNmMessageSentHandler
{
public:
    CNmMessageSentHandlerUT(MockNmChannel& channel) : CNmChannel::CNmMessageSentHandler(channel)
    {
    }
};

class NmMessageSentHandlerTest : public testing::Test
{
public:
    NmMessageSentHandlerTest()
        : config_channel{
            1.0, // m_nmMsgCycleTime
            7.0, // m_nmNetworkTimeout
            10.0, // m_nmRepeatMessageTime
            3.5, // m_nmWaitBusSleepTime
            10,   // m_nmNodeId
            true, // m_hasNmNodeId
          },
          m_nmMessage(config_channel),
          m_channel(config_channel, m_nmMessage),
          nm_sentHandler(m_channel),
          m_dummyMessage {
              {
                  false   // PNI bit
              },          // CBV Info
              {}          // requested pncIdentifier
          }
    {
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    CNmChannelConfig config_channel;
    CNmMessage m_nmMessage;
    MockNmChannel m_channel;
    CNmMessageSentHandlerUT nm_sentHandler;
    CNmMessageData m_dummyMessage;
};

TEST_F(NmMessageSentHandlerTest, onNotified_shallCallOnNmMessageSentOfChannel)
{
    EXPECT_CALL(m_channel, onNmMessageSent(Ref(m_dummyMessage))).Times(1);
    nm_sentHandler.onNotified(m_dummyMessage);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
