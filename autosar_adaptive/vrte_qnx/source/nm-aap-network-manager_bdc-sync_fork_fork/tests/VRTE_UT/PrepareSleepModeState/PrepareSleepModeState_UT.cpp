#include "PrepareSleepModeState.h"
#include "Stubs/nm_timer.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;

using namespace nm;
namespace nm
{
CNmTimer s_nmTimer;
} // namespace nm

class CPrepareSleepModeState_UT : public CPrepareSleepModeState
{
public:
    CPrepareSleepModeState_UT(const double a) : CPrepareSleepModeState(a)
    {
    }
};

class CPrepareSleepModeStateTest : public testing::Test
{
public:
    explicit CPrepareSleepModeStateTest(const double period) : prepare_sleep_mode(period)
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
    CPrepareSleepModeState_UT prepare_sleep_mode;
};

class CPrepareSleepModeStateTest_UT : public CPrepareSleepModeStateTest
{
public:
    CPrepareSleepModeStateTest_UT() : CPrepareSleepModeStateTest(10)
    {
    }
};

class CPrepareSleepModeStateTest_TimerExpired : public CPrepareSleepModeStateTest
{
public:
    CPrepareSleepModeStateTest_TimerExpired() : CPrepareSleepModeStateTest(1)
    {
    }
};

class PrepareSleepToNetworkSateTransactionTest : public CPrepareSleepModeStateTest_UT,
                                                 public testing::WithParamInterface<std::pair<bool, bool>>
{
};

TEST_F(CPrepareSleepModeStateTest_UT, onEntry_shallRemainInPrepareSleepModeWhenTimerNotExpired)
{
    prepare_sleep_mode.initialize();
    ENetworkMode current_mode = prepare_sleep_mode.onEntry(false);
    prepare_sleep_mode.terminate();
    EXPECT_EQ(current_mode, ENetworkMode::prepareBusSleep);
}

TEST_F(CPrepareSleepModeStateTest_TimerExpired, onEntry_shallGoToBusSleepModeWhenTimerExpired)
{
    prepare_sleep_mode.onWaitBusExpiry();
    ENetworkMode current_mode = prepare_sleep_mode.onEntry(false);
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

TEST_P(PrepareSleepToNetworkSateTransactionTest, process_shallGoToNetworkModeWhenAnyMessagesAppearOrNetworkIsRequested)
{
    EXPECT_CALL(s_nmTimer, stopTimer(_));
    // First: When network is requested and messages are not appeared
    // Second: When network is not requested but a message is appeared
    ENetworkMode current_mode = prepare_sleep_mode.process(GetParam().first, GetParam().second);
    EXPECT_EQ(current_mode, ENetworkMode::network);
}

TEST_F(CPrepareSleepModeStateTest_UT, process_shallRemainInPrepareSleepModeWhenNoMessagesAppearAndTimerNotExpired)
{
    ENetworkMode current_mode = prepare_sleep_mode.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::prepareBusSleep);
}

TEST_F(CPrepareSleepModeStateTest_UT, process_shallGoToBusSleepModeWhenNoMessageAppearsAndTimerExpired)
{
    prepare_sleep_mode.onWaitBusExpiry();
    ENetworkMode current_mode = prepare_sleep_mode.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

TEST_P(PrepareSleepToNetworkSateTransactionTest, process_shallDoNothingOnNetworkMode)
{
    // onNmMessageSent calls have no effect on process(true, false / false, true / true, true).
    EXPECT_CALL(s_nmTimer, stopTimer(_));
    prepare_sleep_mode.onNmMessageSent();
    ENetworkMode current_mode = prepare_sleep_mode.process(GetParam().first, GetParam().second);
    EXPECT_EQ(current_mode, ENetworkMode::network);
}

TEST_F(CPrepareSleepModeStateTest_UT, onNmMessageSent_shallDoNothingOnNotNetworkMode)
{
    // onNmMessageSent calls have no effect on process(false, false) and timer not expired.
    prepare_sleep_mode.onNmMessageSent();
    ENetworkMode current_mode = prepare_sleep_mode.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::prepareBusSleep);

    // onNmMessageSent calls have no effect on process(false, false) and timer expired.
    prepare_sleep_mode.onNmMessageSent();
    prepare_sleep_mode.onWaitBusExpiry();
    current_mode = prepare_sleep_mode.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

TEST_F(CPrepareSleepModeStateTest_UT, process_do_nothing)
{
    EXPECT_CALL(s_nmTimer, stopTimer(_)).Times(0);
    prepare_sleep_mode.onWaitBusExpiry();
    ENetworkMode current_mode = prepare_sleep_mode.process(true, false);
    EXPECT_EQ(current_mode, ENetworkMode::network);
}

TEST_P(PrepareSleepToNetworkSateTransactionTest, onNmPnRequestedStateUpdate_shallDoNothingOnNetworkModeWhenArgumentTrue)
{
    // onNmPnRequestedStateUpdate(true) calls have no effect on process(true, false / false, true / true, true).
    EXPECT_CALL(s_nmTimer, stopTimer(_));
    prepare_sleep_mode.onNmPnRequestedStateUpdate(true);
    ENetworkMode current_mode = prepare_sleep_mode.process(GetParam().first, GetParam().second);

    EXPECT_EQ(current_mode, ENetworkMode::network);
}

TEST_P(PrepareSleepToNetworkSateTransactionTest, onNmPnRequestedStateUpdate_shallDoNothingOnNetworkModeWhenArgumentFalse)
{
    // onNmPnRequestedStateUpdate(false) calls have no effect on process(true, false / false, true / true, true).
    EXPECT_CALL(s_nmTimer, stopTimer(_));
    prepare_sleep_mode.onNmPnRequestedStateUpdate(false);
    ENetworkMode current_mode = prepare_sleep_mode.process(GetParam().first, GetParam().second);

    EXPECT_EQ(current_mode, ENetworkMode::network);
}

TEST_F(CPrepareSleepModeStateTest_UT, onNmPnRequestedStateUpdate_shallDoNothingOnNotNetworkModeWhenArgumentTrue)
{
    // onNmPnRequestedStateUpdate(true) calls have no effect on process(false, false) and timer not expired.
    prepare_sleep_mode.onNmPnRequestedStateUpdate(true);
    ENetworkMode current_mode = prepare_sleep_mode.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::prepareBusSleep);

    // onNmPnRequestedStateUpdate(true) calls have no effect on process(false, false) and timer expired.
    prepare_sleep_mode.onNmPnRequestedStateUpdate(true);
    prepare_sleep_mode.onWaitBusExpiry();
    current_mode = prepare_sleep_mode.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

TEST_F(CPrepareSleepModeStateTest_UT, onNmPnRequestedStateUpdate_shallDoNothingOnNotNetworkModeWhenArgumentFalse)
{
    // onNmPnRequestedStateUpdate(false) calls have no effect on process(false, false) and timer not expired.
    prepare_sleep_mode.onNmPnRequestedStateUpdate(false);
    ENetworkMode current_mode = prepare_sleep_mode.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::prepareBusSleep);

    // onNmPnRequestedStateUpdate(false) calls have no effect on process(false, false) and timer expired.
    prepare_sleep_mode.onNmPnRequestedStateUpdate(false);
    prepare_sleep_mode.onWaitBusExpiry();
    current_mode = prepare_sleep_mode.process(false, false);
    EXPECT_EQ(current_mode, ENetworkMode::busSleep);
}

void cleanup()
{
    s_nmTimer.~CNmTimer();
}

INSTANTIATE_TEST_CASE_P(inputs,
                         PrepareSleepToNetworkSateTransactionTest,
                         testing::Values(std::make_pair(true, false), std::make_pair(false, true), std::make_pair(true, true)));

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    cleanup();
    return ret;
}
