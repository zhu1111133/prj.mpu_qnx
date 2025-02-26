#include "ReadyToSleepSubState.h"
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

class CReadyToSleepSubState_UT : public CReadyToSleepSubState
{
public:
    CReadyToSleepSubState_UT(const double a) : CReadyToSleepSubState(a)
    {
    }
};

class CReadyToSleepSubStateTest : public testing::Test
{
public:
    explicit CReadyToSleepSubStateTest() : ready_to_sleep(1)
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
    CReadyToSleepSubState_UT ready_to_sleep;
};

MATCHER(isCorrectTimerName, "")
{
    ara::core::String correctTimerName("nmNetworkTimer");
    return arg == correctTimerName;
}

TEST_F(CReadyToSleepSubStateTest, onEntry_shallCallStartTimerAndRestartTimer)
{
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _));
    EXPECT_CALL(s_nmTimer, startTimer(_));
    ready_to_sleep.onEntry();

    EXPECT_CALL(s_nmTimer, restartTimer(_));
    ready_to_sleep.onEntry();
}

TEST_F(CReadyToSleepSubStateTest, process_shallStartTimerAndReturnFalseWhenMessagesAppearAndTimerIsNotRegistered)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(isCorrectTimerName(), std::chrono::duration<double>(1), _, true)).WillOnce(Return(1));
    EXPECT_CALL(s_nmTimer, startTimer(1)).WillOnce(Return(true));
    bool result = ready_to_sleep.process(true);
    EXPECT_FALSE(result);
}

TEST_F(CReadyToSleepSubStateTest, process_shallStartTimerAndReturnFalseWhenMessagesAppearAndTimerIsNotRunning)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).Times(0);
    EXPECT_CALL(s_nmTimer, startTimer(_)).WillOnce(Return(true));
    bool result = ready_to_sleep.process(true);
    EXPECT_FALSE(result);
}

TEST_F(CReadyToSleepSubStateTest, process_shallRestartTimerAndReturnFalseWhenMessagesAppearAndTimerIsRunning)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).Times(0);
    EXPECT_CALL(s_nmTimer, restartTimer(_)).WillOnce(Return(true));
    bool result = ready_to_sleep.process(true);
    EXPECT_FALSE(result);
}

TEST_F(CReadyToSleepSubStateTest, process_shallReturnTrueWhenNoMessagesAppearAndTimerIsExpired)
{
    EXPECT_CALL(s_nmTimer, stopTimer(_));
    ready_to_sleep.m_requestedState     = false;
    ready_to_sleep.m_receivedNewMessage = false;
    ready_to_sleep.onTimeOutExpiry();
    bool result = ready_to_sleep.process(false);
    EXPECT_TRUE(result);
}

TEST_F(CReadyToSleepSubStateTest, process_shallReturnFalseUntilTimerRestartedByMessageReceptionIsExpired)
{
    EXPECT_CALL(s_nmTimer, stopTimer(_));
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, restartTimer(_));

    // Returns false if the timer expires and NM message reception occur simultaneously.
    // Because in that case it will restart the timer.
    ready_to_sleep.onTimeOutExpiry();
    bool result = ready_to_sleep.process(true);
    EXPECT_FALSE(result);

    // Keep return false until the timer expires.
    result = ready_to_sleep.process(false);
    EXPECT_FALSE(result);

    // Return true after the timer expired. (and NM messages are sent or received)
    EXPECT_CALL(s_nmTimer, stopTimer(_));
    ready_to_sleep.onTimeOutExpiry();
    result = ready_to_sleep.process(false);
    EXPECT_TRUE(result);
}

TEST_F(CReadyToSleepSubStateTest, onTimeOutExpiryOnNoCom)
{
    EXPECT_CALL(s_nmTimer, stopTimer(_));
    ready_to_sleep.m_requestedState     = false;
    ready_to_sleep.m_receivedNewMessage = false;
    ready_to_sleep.onTimeOutExpiry();
}

TEST_F(CReadyToSleepSubStateTest, onTimeOutExpiryOnFullCom)
{
    EXPECT_CALL(s_nmTimer, stopTimer(_)).Times(0);
    ready_to_sleep.m_requestedState     = true;
    ready_to_sleep.m_receivedNewMessage = false;
    ready_to_sleep.onTimeOutExpiry();
}

TEST_F(CReadyToSleepSubStateTest, process_shallReturnFalseWhenNoMessagesAppearAndTimerIsNotExpired)
{
    bool result = ready_to_sleep.process(false);
    EXPECT_FALSE(result);
}

TEST_F(CReadyToSleepSubStateTest, onMessageSent_shallStartTimerWhenTimerIsNotRegistered)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(isCorrectTimerName(), std::chrono::duration<double>(1), _, true)).WillOnce(Return(1));
    EXPECT_CALL(s_nmTimer, startTimer(1)).WillOnce(Return(true));
    ready_to_sleep.onMessageSent();
}

TEST_F(CReadyToSleepSubStateTest, onMessageSent_shallStartTimerWhenTimerIsNotRunning)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).Times(0);
    EXPECT_CALL(s_nmTimer, startTimer(_)).WillOnce(Return(true));
    ready_to_sleep.onMessageSent();
}

TEST_F(CReadyToSleepSubStateTest, onMessageSent_shallRestartTimerWhenTimerIsRunning)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).Times(0);
    EXPECT_CALL(s_nmTimer, restartTimer(_)).WillOnce(Return(true));
    ready_to_sleep.onMessageSent();
}

TEST_F(CReadyToSleepSubStateTest, process_shallReturnFalseUntilTimerRestartedByMessageSendingIsExpired)
{
    EXPECT_CALL(s_nmTimer, stopTimer(_));
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, restartTimer(_));

    // Returns false if NM message was sent immediately after the timer expires.(although such use cases probably do not exist.)
    // Because in that case it will restart the timer.
    ready_to_sleep.onTimeOutExpiry();
    ready_to_sleep.onMessageSent();
    bool result = ready_to_sleep.process(false);
    EXPECT_FALSE(result);

    // Keep return false until the timer expires.
    result = ready_to_sleep.process(false);
    EXPECT_FALSE(result);

    // Return true after the timer expired. (and NM messages are sent or received)
    EXPECT_CALL(s_nmTimer, stopTimer(_));
    ready_to_sleep.onTimeOutExpiry();
    result = ready_to_sleep.process(false);
    EXPECT_TRUE(result);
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
