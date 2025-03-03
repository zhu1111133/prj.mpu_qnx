#include "SleepModeState.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;

using namespace nm;

class CSleepModeStateTest : public testing::Test
{
public:
    explicit CSleepModeStateTest()
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
    CSleepModeState sleep_mode_state;
};

TEST_F(CSleepModeStateTest, onEntry_shallEnterSleepMode)
{
    sleep_mode_state.initialize();
    ENetworkMode current_mode = sleep_mode_state.onEntry(false);
    sleep_mode_state.terminate();
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

TEST_F(CSleepModeStateTest, process_shallGoToNetworkModeWhenNetworkIsRequestedAndAnyMessagesAppear)
{
    ENetworkMode current_mode = sleep_mode_state.process(true, true);
    EXPECT_EQ(current_mode, ENetworkMode::network);
}

TEST_F(CSleepModeStateTest, process_shallGoToNetworkModeWhenNetworkIsRequestedAndNoMessagesAppear)
{
    ENetworkMode current_mode = sleep_mode_state.process(true, false);
    EXPECT_EQ(current_mode, ENetworkMode::network);
}

TEST_F(CSleepModeStateTest, process_shallRemainInBusSleepModeWhenNetworkIsNotRequestedAndAnyMessagesAppear)
{
    ENetworkMode current_mode = sleep_mode_state.process(false, true);
    EXPECT_EQ(current_mode, ENetworkMode::network);
}

TEST_F(CSleepModeStateTest, process_shallRemainInBusSleepModeWhenNetworkIsNotRequestedAndNoMessagesAppear)
{
    ENetworkMode current_mode = sleep_mode_state.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

TEST_F(CSleepModeStateTest, onNmMessageSent_shallDoNothing)
{
    // onNmMessageSent calls have no effect on process(true, true).
    sleep_mode_state.onNmMessageSent();
    ENetworkMode current_mode = sleep_mode_state.process(true, true);
    EXPECT_EQ(current_mode, ENetworkMode::network);

    // onNmMessageSent calls have no effect on process(true, false).
    sleep_mode_state.onNmMessageSent();
    current_mode = sleep_mode_state.process(true, false);
    EXPECT_EQ(current_mode, ENetworkMode::network);

    // onNmMessageSent calls have no effect on process(false, true).
    sleep_mode_state.onNmMessageSent();
    current_mode = sleep_mode_state.process(false, true);
    EXPECT_EQ(current_mode, ENetworkMode::network);

    // onNmMessageSent calls have no effect on process(false, false).
    sleep_mode_state.onNmMessageSent();
    current_mode = sleep_mode_state.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

TEST_F(CSleepModeStateTest, onNmPnRequestedStateUpdate_shallDoNothing)
{
    // onNmPnRequestedStateUpdate(true) calls have no effect on process(true, true).
    sleep_mode_state.onNmPnRequestedStateUpdate(true);
    ENetworkMode current_mode = sleep_mode_state.process(true, true);
    EXPECT_EQ(current_mode, ENetworkMode::network);

    // onNmPnRequestedStateUpdate(true) calls have no effect on process(true, false).
    sleep_mode_state.onNmPnRequestedStateUpdate(true);
    current_mode = sleep_mode_state.process(true, false);
    EXPECT_EQ(current_mode, ENetworkMode::network);

    // onNmPnRequestedStateUpdate(true) calls have no effect on process(false, true).
    sleep_mode_state.onNmPnRequestedStateUpdate(true);
    current_mode = sleep_mode_state.process(false, true);
    EXPECT_EQ(current_mode, ENetworkMode::network);

    // onNmPnRequestedStateUpdate(true) calls have no effect on process(false, false).
    sleep_mode_state.onNmPnRequestedStateUpdate(true);
    current_mode = sleep_mode_state.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);

    // onNmPnRequestedStateUpdate(false) calls have no effect on process(true, true).
    sleep_mode_state.onNmPnRequestedStateUpdate(false);
    current_mode = sleep_mode_state.process(true, true);
    EXPECT_EQ(current_mode, ENetworkMode::network);

    // onNmPnRequestedStateUpdate(false) calls have no effect on process(true, false).
    sleep_mode_state.onNmPnRequestedStateUpdate(false);
    current_mode = sleep_mode_state.process(true, false);
    EXPECT_EQ(current_mode, ENetworkMode::network);

    // onNmPnRequestedStateUpdate(false) calls have no effect on process(false, true).
    sleep_mode_state.onNmPnRequestedStateUpdate(false);
    current_mode = sleep_mode_state.process(false, true);
    EXPECT_EQ(current_mode, ENetworkMode::network);

    // onNmPnRequestedStateUpdate(false) calls have no effect on process(false, false).
    sleep_mode_state.onNmPnRequestedStateUpdate(false);
    current_mode = sleep_mode_state.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
