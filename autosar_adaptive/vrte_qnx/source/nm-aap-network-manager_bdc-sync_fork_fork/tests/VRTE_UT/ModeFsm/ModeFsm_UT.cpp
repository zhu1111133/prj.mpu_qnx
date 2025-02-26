#include "ModeFsm.h"
#include "Stubs/MockState.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;

using namespace nm;

class CModeFsmTest : public testing::Test
{
public:
    CModeFsmTest()
    {
    }
    virtual void SetUp()
    {
    }

    CModeFsm getFsm()
    {
        return CModeFsm(FsmStatesArray{&sleep_state, &prepare_bus_sleep_state, &network_state}, ENetworkMode::busSleep);
    }

    virtual void TearDown()
    {
    }
    CMockState network_state;
    CMockState prepare_bus_sleep_state;
    CMockState sleep_state;
};

class ModeFsmProcessTest : public CModeFsmTest, public testing::WithParamInterface<std::pair<bool, bool>>
{
public:
    ModeFsmProcessTest()
    {
    }
};

TEST_F(CModeFsmTest, initialize_exec)
{
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    CModeFsm mode_fsm = getFsm();
    EXPECT_CALL(sleep_state, initialize()).Times(1);
    EXPECT_CALL(network_state, initialize()).Times(1);
    EXPECT_CALL(prepare_bus_sleep_state, initialize()).Times(1);
    mode_fsm.initialize();
}

TEST_F(CModeFsmTest, terminate_exec)
{
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    CModeFsm mode_fsm = getFsm();
    EXPECT_CALL(sleep_state, terminate()).Times(1);
    EXPECT_CALL(network_state, terminate()).Times(1);
    EXPECT_CALL(prepare_bus_sleep_state, terminate()).Times(1);
    mode_fsm.terminate();
}

TEST_F(CModeFsmTest, changeState_shallRemainInCurrentStateWhenNetworkModeIsInvalid)
{
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    CModeFsm mode_fsm = getFsm();
    mode_fsm.changeState(ENetworkMode::size, false);
    ENetworkMode current_mode = mode_fsm.getCurrentMode();
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

TEST_F(CModeFsmTest, changeState_shallChangeToNetworkModeWhenInBusSleepStateNetworkModeIsRequested)
{
    // If Network is requested then it will enter Repeat message sub state.
    // When the Repeat message sub state timer has expired, it goes to Normal sub state
    // if Network is still requested otherwise it goes to Ready to sleep sub state
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    CModeFsm mode_fsm = getFsm();
    EXPECT_CALL(network_state, onEntry(false)).WillOnce(Return(ENetworkMode::network));
    mode_fsm.changeState(ENetworkMode::network, false);
    ENetworkMode current_mode = mode_fsm.getCurrentMode();
    EXPECT_EQ(current_mode, ENetworkMode::network);
}

TEST_F(CModeFsmTest, process_shallGoToBusSleepStateWhenTimerInNetworkModeAndPrepareBusSleepAreExpired)
{
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    CModeFsm mode_fsm = getFsm();
    // Step 1: Network is requested
    EXPECT_CALL(network_state, onEntry(true)).WillOnce(Return(ENetworkMode::network));
    mode_fsm.changeState(ENetworkMode::network, true);
    // Step 2: In Network State no messages appear and Network is not requested
    // and the NmTimeOut is expired
    EXPECT_CALL(network_state, process(false, false)).WillOnce(Return(ENetworkMode::prepareBusSleep));
    EXPECT_CALL(prepare_bus_sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::prepareBusSleep));
    mode_fsm.process(false, false);
    ENetworkMode current_mode = mode_fsm.getCurrentMode();
    EXPECT_EQ(current_mode, ENetworkMode::prepareBusSleep);
    // Step 3: In Prepare to sleep state also no messages appear and Network is
    // not requested and the bus-sleep-timer is expired
    EXPECT_CALL(prepare_bus_sleep_state, process(false, false)).WillOnce(Return(ENetworkMode::busSleep));
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    mode_fsm.process(false, false);
    current_mode = mode_fsm.getCurrentMode();
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

TEST_F(CModeFsmTest, process_shallNotChangeStatesWhenTimersAreNotExpired)
{
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    CModeFsm mode_fsm = getFsm();
    // Step 1: Change the state to Prepare to sleep, If the Prepare-sleep-timer is
    // not expired and nothing is triggered, the state machine must stay in this
    // state.
    EXPECT_CALL(prepare_bus_sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::prepareBusSleep));
    mode_fsm.changeState(ENetworkMode::prepareBusSleep, false);
    EXPECT_CALL(prepare_bus_sleep_state, process(false, false)).WillOnce(Return(ENetworkMode::prepareBusSleep));
    mode_fsm.process(false, false);
    ENetworkMode current_mode = mode_fsm.getCurrentMode();
    EXPECT_EQ(current_mode, ENetworkMode::prepareBusSleep);
    // Step 2: Change the state to Network when messages are appeared
    EXPECT_CALL(prepare_bus_sleep_state, process(false, true)).WillOnce(Return(ENetworkMode::network));
    EXPECT_CALL(network_state, onEntry(false)).WillOnce(Return(ENetworkMode::network));
    mode_fsm.process(false, true);
    current_mode = mode_fsm.getCurrentMode();
    EXPECT_EQ(current_mode, ENetworkMode::network);
    // Step 3: If the NmTimeOut timer is not expired and nothing is triggered,
    // the state machine must stay in this state(in ready-to-sleep sub state).
    EXPECT_CALL(network_state, process(false, false)).WillOnce(Return(ENetworkMode::network));
    mode_fsm.process(false, false);
    current_mode = mode_fsm.getCurrentMode();
    EXPECT_EQ(current_mode, ENetworkMode::network);
}

TEST_P(ModeFsmProcessTest, process_shallGoToNetworkStateFromPrepareToSleepStateWhenAnyMessagesAppearOrNetworkIsRequested)
{
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    CModeFsm mode_fsm = getFsm();
    // Step 1: Change the state to Prepare-Sleep-bus
    EXPECT_CALL(prepare_bus_sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::prepareBusSleep));
    mode_fsm.changeState(ENetworkMode::prepareBusSleep, false);
    // Step 2: Messages appear or Network is requested while the state machine is
    // in Prepare-Sleep-bus
    EXPECT_CALL(prepare_bus_sleep_state, process(GetParam().first, GetParam().second))
        .WillOnce(Return(ENetworkMode::network));
    EXPECT_CALL(network_state, onEntry(GetParam().first)).WillOnce(Return(ENetworkMode::network));
    mode_fsm.process(GetParam().first, GetParam().second);
    ENetworkMode current_mode = mode_fsm.getCurrentMode();
    EXPECT_EQ(current_mode, ENetworkMode::network);
}

INSTANTIATE_TEST_CASE_P(Inputs,
                         ModeFsmProcessTest,
                         testing::Values(std::make_pair(false, true),
                                         std::make_pair(true, false),
                                         std::make_pair(true, true)));

TEST_F(CModeFsmTest, onNmMessageSent_shallCallOnNmMessageSentOfCurrentState)
{
    // Step 1: onNmMessageSent call in BusSleep-State
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    CModeFsm mode_fsm = getFsm();
    EXPECT_CALL(sleep_state, onNmMessageSent()).Times(1);
    mode_fsm.onNmMessageSent();

    // Step 2: onNmMessageSent call in Network-State
    EXPECT_CALL(network_state, onEntry(true)).WillOnce(Return(ENetworkMode::network));
    EXPECT_CALL(network_state, onNmMessageSent()).Times(1);
    mode_fsm.changeState(ENetworkMode::network, true);
    mode_fsm.onNmMessageSent();

    // Step 3: onNmMessageSent call in PrepareBusSleep-State
    EXPECT_CALL(prepare_bus_sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::prepareBusSleep));
    EXPECT_CALL(prepare_bus_sleep_state, onNmMessageSent()).Times(1);
    mode_fsm.changeState(ENetworkMode::prepareBusSleep, false);
    mode_fsm.onNmMessageSent();
}

TEST_F(CModeFsmTest, onNmPnRequestedStateUpdate_shallCallOnNmPnRequestedStateUpdateOfCurrentStateWhenArgumentTrue)
{
    // Step 1: onNmPnRequestedStateUpdate(true) call in BusSleep-State
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    CModeFsm mode_fsm = getFsm();
    EXPECT_CALL(sleep_state, onNmPnRequestedStateUpdate(true)).Times(1);
    mode_fsm.onNmPnRequestedStateUpdate(true);

    // Step 2: onNmPnRequestedStateUpdate(true) call in Network-State
    EXPECT_CALL(network_state, onEntry(true)).WillOnce(Return(ENetworkMode::network));
    EXPECT_CALL(network_state, onNmPnRequestedStateUpdate(true)).Times(1);
    mode_fsm.changeState(ENetworkMode::network, true);
    mode_fsm.onNmPnRequestedStateUpdate(true);

    // Step 3: onNmPnRequestedStateUpdate(true) call in PrepareBusSleep-State
    EXPECT_CALL(prepare_bus_sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::prepareBusSleep));
    EXPECT_CALL(prepare_bus_sleep_state, onNmPnRequestedStateUpdate(true)).Times(1);
    mode_fsm.changeState(ENetworkMode::prepareBusSleep, false);
    mode_fsm.onNmPnRequestedStateUpdate(true);
}

TEST_F(CModeFsmTest, onNmPnRequestedStateUpdate_shallCallOnNmPnRequestedStateUpdateOfCurrentStateWhenArgumentFalse)
{
    // Step 1: onNmPnRequestedStateUpdate(false) call in BusSleep-State
    EXPECT_CALL(sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::busSleep));
    CModeFsm mode_fsm = getFsm();
    EXPECT_CALL(sleep_state, onNmPnRequestedStateUpdate(false)).Times(1);
    mode_fsm.onNmPnRequestedStateUpdate(false);

    // Step 2: onNmPnRequestedStateUpdate(false) call in Network-State
    EXPECT_CALL(network_state, onEntry(true)).WillOnce(Return(ENetworkMode::network));
    EXPECT_CALL(network_state, onNmPnRequestedStateUpdate(false)).Times(1);
    mode_fsm.changeState(ENetworkMode::network, true);
    mode_fsm.onNmPnRequestedStateUpdate(false);

    // Step 3: onNmPnRequestedStateUpdate(false) call in PrepareBusSleep-State
    EXPECT_CALL(prepare_bus_sleep_state, onEntry(false)).WillOnce(Return(ENetworkMode::prepareBusSleep));
    EXPECT_CALL(prepare_bus_sleep_state, onNmPnRequestedStateUpdate(false)).Times(1);
    mode_fsm.changeState(ENetworkMode::prepareBusSleep, false);
    mode_fsm.onNmPnRequestedStateUpdate(false);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
