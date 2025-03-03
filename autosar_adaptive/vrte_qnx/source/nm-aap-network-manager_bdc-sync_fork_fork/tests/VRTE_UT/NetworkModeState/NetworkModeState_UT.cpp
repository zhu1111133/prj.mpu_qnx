#include "Stubs/NormalSubState.h"
#include "Stubs/ReadyToSleepSubState.h"
#include "Stubs/RepeatMessageSubState.h"
#include "Stubs/nm_timer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#define private public
#include "NetworkModeState.h"
#undef private

using ::testing::_;
using ::testing::Return;
using namespace nm;

namespace nm
{
CNmTimer s_nmTimer;
} // namespace nm

class CNetworkModeStateUT : public CNetworkModeState
{
public:
    CNetworkModeStateUT(const CNmChannelConfig& config, CNmMessage& msg)
        : CNetworkModeState(config, msg)
    {
    }
    using CNetworkModeState::m_normal;
    using CNetworkModeState::m_readyToSleep;
    using CNetworkModeState::m_repeatMsg;
    using CNetworkModeState::m_stateIsNormal;
    using CNetworkModeState::m_stateIsRepeat;
    using CNetworkModeState::m_networkRequested;
    using CNetworkModeState::m_pnHandleMultipleNetworkRequests;
};

class CNetworkModeStateTest : public testing::Test
{
public:
    explicit CNetworkModeStateTest() : network_mode_state(m_config, m_nmMessage)
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
    CNetworkModeStateUT network_mode_state;
    CNmChannelConfig m_config;
    CNmMessage m_nmMessage;
};

class CSubStateIsNormal : public CNetworkModeStateTest
{
public:
    CSubStateIsNormal()
    {
        network_mode_state.m_stateIsNormal = true;
        network_mode_state.m_stateIsRepeat = false;
    }
};

class CSubStateIsRepeat : public CNetworkModeStateTest
{
public:
    CSubStateIsRepeat()
    {
        network_mode_state.m_stateIsNormal = true;
        network_mode_state.m_stateIsRepeat = true;
    }
};

class CSubStateIsReady : public CNetworkModeStateTest
{
public:
    CSubStateIsReady()
    {
        network_mode_state.m_stateIsNormal = false;
        network_mode_state.m_stateIsRepeat = false;
    }
};

TEST_F(CNetworkModeStateTest, initialize_exec)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, initialize()).Times(1);
    network_mode_state.initialize();
}

TEST_F(CNetworkModeStateTest, terminate_exec)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, terminate()).Times(1);
    network_mode_state.terminate();
}

TEST_F(CNetworkModeStateTest, onEntry_shallGoToRepeatMsgStateWhenArgumentTrue)
{
    EXPECT_CALL(network_mode_state.m_readyToSleep, onEntry());
    EXPECT_CALL(network_mode_state.m_repeatMsg, onEntry());
    EXPECT_CALL(network_mode_state.m_normal, onEntry());
    ENetworkMode currentMode = network_mode_state.onEntry(true);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, true);
}

TEST_F(CNetworkModeStateTest, onEntry_shallGoToRepeatMsgStateWhenArgumentFalse)
{
    EXPECT_CALL(network_mode_state.m_readyToSleep, onEntry());
    EXPECT_CALL(network_mode_state.m_repeatMsg, onEntry());
    EXPECT_CALL(network_mode_state.m_normal, onEntry());
    ENetworkMode currentMode = network_mode_state.onEntry(false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, false);
}

TEST_F(CNetworkModeStateTest, process_shallGoToNormalOperationStateWhenNetworkRequested)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, onEntry());
    EXPECT_CALL(network_mode_state.m_normal, startMsgCycleTimer());
    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
}

TEST_F(CSubStateIsRepeat, process_shallGoToNormalOperationStateWhenNetworkRequestedAndNormalSubStateTimerIsExpired)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_readyToSleep, onEntry());
    EXPECT_CALL(network_mode_state.m_repeatMsg, isImmediateSendingCompleted()).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, isMessageCycleTimerStarted()).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_normal, startMsgCycleTimer());
    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, false);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
}

TEST_F(CSubStateIsRepeat, process_shallGoToNormalOperationStateWhenNetworkRequestedAndNormalSubStateTimerIsNotExpired)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false));
    EXPECT_CALL(network_mode_state.m_normal, isMessageCycleTimerStarted()).WillOnce(Return(true));
    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, false);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
}

TEST_F(CSubStateIsNormal, process_shallGoToNormalOperationStateWhenNetworkRequestedAndNormalSubStateTimerIsExpired)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_readyToSleep, onEntry());
    EXPECT_CALL(network_mode_state.m_normal, isMessageCycleTimerStarted()).WillOnce(Return(true));
    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, false);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
}

TEST_F(CSubStateIsNormal, process_shallGoToNormalOperationStateWhenNetworkRequestedAndNormalSubStateTimerIsNotExpired)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false));
    EXPECT_CALL(network_mode_state.m_normal, isMessageCycleTimerStarted()).WillOnce(Return(true));
    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, false);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
}

TEST_F(CSubStateIsNormal,
       process_shallGoToReadySleepStateWhenNetworkIsNotRequested_NormalAndReadyToSleepTimerIsNotExpired)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_normal, onTimeOutExpiry());
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_normal, stopMsgCycleTimer());
    ENetworkMode currentMode = network_mode_state.process(false, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, false);
}

TEST_F(CSubStateIsNormal,
       process_shallGoToPrepareSleepModeWhenNetworkIsNotRequested_NormalTimerIsNotExpiredAndReadyToSleepTimerIsExpired)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_normal, onTimeOutExpiry());
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, stopMsgCycleTimer());
    ENetworkMode currentMode = network_mode_state.process(false, false);
    EXPECT_EQ(currentMode, ENetworkMode::prepareBusSleep);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, false);
}

TEST_F(CSubStateIsNormal, process_shallGoToPrepareSleepModeWhenNetworkIsNotRequested_NormalAndReadyToSleepTimerIsExpired)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, stopMsgCycleTimer());
    ENetworkMode currentMode = network_mode_state.process(false, false);
    EXPECT_EQ(currentMode, ENetworkMode::prepareBusSleep);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, false);
}

TEST_F(CSubStateIsNormal,
       process_shallGoToReadySleepStateWhenNetworkIsNotRequested_NormalTimerIsExpiredAndReadyToSleepTimerIsNotExpired)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_normal, stopMsgCycleTimer());
    ENetworkMode currentMode = network_mode_state.process(false, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, false);
}

TEST_F(CNetworkModeStateTest, process_shallGoToPrepareSleepModeWhenNetworkIsNotRequested_stateIsNormalIsFalse)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false)).WillOnce(Return(true));
    ENetworkMode currentMode = network_mode_state.process(false, false);
    EXPECT_EQ(currentMode, ENetworkMode::prepareBusSleep);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, false);
}

TEST_F(CNetworkModeStateTest, process_shallRemainInRepeatMsgStateWhenRepeatMsgTimerIsNotExpired)
{
    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false));
    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
}

TEST_F(CSubStateIsRepeat, process_shallChangeRepeatMessageStateToRepeatMessageState)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = true;
    network_mode_state.m_networkRequested = false;
    network_mode_state.m_normal.m_requestedState         = false;
    network_mode_state.m_readyToSleep.m_requestedState   = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_networkRequested, false);

    EXPECT_CALL(network_mode_state.m_repeatMsg, onEntry());
    EXPECT_CALL(network_mode_state.m_repeatMsg, getImmediateSendCounts()).WillOnce(Return(3U));
    EXPECT_CALL(network_mode_state.m_normal, stopMsgCycleTimer());
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false));

    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, true);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, true);
}

TEST_F(CSubStateIsRepeat, process_shallChangeRepeatMessageStateToRepeatMessageStateWhenGetImmediateSendCountsReturnZero)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = true;
    network_mode_state.m_networkRequested = false;
    network_mode_state.m_normal.m_requestedState         = false;
    network_mode_state.m_readyToSleep.m_requestedState   = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_networkRequested, false);

    EXPECT_CALL(network_mode_state.m_repeatMsg, onEntry());
    EXPECT_CALL(network_mode_state.m_repeatMsg, getImmediateSendCounts()).WillOnce(Return(0U));
    EXPECT_CALL(network_mode_state.m_normal, stopMsgCycleTimer()).Times(0);
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false));

    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, true);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, true);
}

TEST_F(CSubStateIsReady, process_shallChangeReadySleepStateToRepeatMessageState)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = true;
    network_mode_state.m_networkRequested = false;
    network_mode_state.m_normal.m_requestedState         = false;
    network_mode_state.m_readyToSleep.m_requestedState   = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, false);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, false);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_networkRequested, false);

    EXPECT_CALL(network_mode_state.m_repeatMsg, onEntry());
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false));
    EXPECT_CALL(network_mode_state.m_normal, isMessageCycleTimerStarted()).WillOnce(Return(true));

    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, true);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, true);
}

TEST_F(CSubStateIsNormal, process_shallRemainNormalOperationState)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = true;
    network_mode_state.m_networkRequested = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, false);
    EXPECT_EQ(network_mode_state.m_networkRequested, false);

    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, process(false)).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_readyToSleep, onEntry());
    EXPECT_CALL(network_mode_state.m_normal, isMessageCycleTimerStarted()).WillOnce(Return(true));

    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, false);
    EXPECT_EQ(network_mode_state.m_networkRequested, true);
}

TEST_F(CSubStateIsRepeat, process_shallRemainRepeatMessageStateWhenIsImmediateSendingCompletedReturnTrue)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = true;
    network_mode_state.m_networkRequested = true;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, true);

    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_normal, isMessageCycleTimerStarted()).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_repeatMsg, isImmediateSendingCompleted()).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, startMsgCycleTimer());

    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, true);
}

TEST_F(CSubStateIsRepeat, process_shallRemainRepeatMessageStateWhenConfigInvalid)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = false;
    network_mode_state.m_networkRequested = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, false);

    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_normal, isMessageCycleTimerStarted()).WillOnce(Return(true));

    ENetworkMode currentMode = network_mode_state.process(true, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, true);
}

TEST_F(CSubStateIsRepeat, process_shallRemainRepeatMessageStateWhenNotNetworkRequested)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = true;
    network_mode_state.m_networkRequested = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, false);

    EXPECT_CALL(network_mode_state.m_repeatMsg, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_readyToSleep, process(false)).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_normal, isMessageCycleTimerStarted()).WillOnce(Return(true));

    ENetworkMode currentMode = network_mode_state.process(false, false);
    EXPECT_EQ(currentMode, ENetworkMode::network);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_networkRequested, false);
}

TEST_F(CSubStateIsRepeat, onNmPnRequestedStateUpdate_shallChangeRepeatMessageStateToRepeatMessageState)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = true;
    network_mode_state.m_normal.m_requestedState         = false;
    network_mode_state.m_readyToSleep.m_requestedState   = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, false);

    EXPECT_CALL(network_mode_state.m_repeatMsg, onEntry());
    EXPECT_CALL(network_mode_state.m_repeatMsg, getImmediateSendCounts()).WillOnce(Return(3U));
    EXPECT_CALL(network_mode_state.m_normal, stopMsgCycleTimer());

    network_mode_state.onNmPnRequestedStateUpdate(true);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, true);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, true);
}

TEST_F(CSubStateIsRepeat, onNmPnRequestedStateUpdate_shallRemainRepeatMessageStateWhenConfigInvalid)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = false;
    network_mode_state.m_normal.m_requestedState         = false;
    network_mode_state.m_readyToSleep.m_requestedState   = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, false);

    network_mode_state.onNmPnRequestedStateUpdate(true);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, false);
}

TEST_F(CSubStateIsRepeat, onNmPnRequestedStateUpdate_shallRemainRepeatMessageStateWhenArgumentFalse)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = true;
    network_mode_state.m_normal.m_requestedState         = false;
    network_mode_state.m_readyToSleep.m_requestedState   = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, false);

    network_mode_state.onNmPnRequestedStateUpdate(false);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, false);
}

TEST_F(CSubStateIsNormal, onNmPnRequestedStateUpdate_shallChangeNomarlOperationStateToRepeatMessageState)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = true;
    network_mode_state.m_normal.m_requestedState         = false;
    network_mode_state.m_readyToSleep.m_requestedState   = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, false);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, false);

    EXPECT_CALL(network_mode_state.m_repeatMsg, onEntry());
    EXPECT_CALL(network_mode_state.m_normal, stopMsgCycleTimer());

    network_mode_state.onNmPnRequestedStateUpdate(true);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, true);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, true);
}

TEST_F(CSubStateIsReady, onNmPnRequestedStateUpdate_shallChangeReadySleepStateToRepeatMessageState)
{
    network_mode_state.m_pnHandleMultipleNetworkRequests = true;
    network_mode_state.m_normal.m_requestedState         = false;
    network_mode_state.m_readyToSleep.m_requestedState   = false;

    EXPECT_EQ(network_mode_state.m_stateIsNormal, false);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, false);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, false);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, false);

    EXPECT_CALL(network_mode_state.m_repeatMsg, onEntry());
    EXPECT_CALL(network_mode_state.m_normal, isMessageCycleTimerStarted()).WillOnce(Return(false));
    EXPECT_CALL(network_mode_state.m_repeatMsg, isImmediateSendingCompleted()).WillOnce(Return(true));
    EXPECT_CALL(network_mode_state.m_normal, startMsgCycleTimer());

    network_mode_state.onNmPnRequestedStateUpdate(true);
    EXPECT_EQ(network_mode_state.m_stateIsNormal, true);
    EXPECT_EQ(network_mode_state.m_stateIsRepeat, true);
    EXPECT_EQ(network_mode_state.m_normal.m_requestedState, true);
    EXPECT_EQ(network_mode_state.m_readyToSleep.m_requestedState, true);
}

TEST_F(CNetworkModeStateTest, onNmMessageSent_shallCallOnMessageSentOfReadySleepState)
{
    EXPECT_CALL(network_mode_state.m_readyToSleep, onMessageSent()).Times(1);
    network_mode_state.onNmMessageSent();
}

TEST_F(CSubStateIsReady, processMsgCycleTimerControl_shallAfterStateIsNone)
{
    network_mode_state.processMsgCycleTimerControl(ENmNetworkModeSubStateType::none, ENmNetworkModeSubStateType::none, false);
}

void cleanup()
{
    s_nmTimer.~CNmTimer();
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    cleanup();
    return ret;
}
