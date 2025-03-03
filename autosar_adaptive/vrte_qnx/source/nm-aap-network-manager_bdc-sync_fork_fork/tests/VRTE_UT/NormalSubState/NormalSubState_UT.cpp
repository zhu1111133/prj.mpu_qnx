#define protected public
#include "NormalSubState.h"
#undef protected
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

class CNormalSubState_UT : public CNormalSubState
{
public:
    CNormalSubState_UT(double a, CNmMessage& msg) : CNormalSubState(a, msg)
    {
    }
};

class CNormalSubStateTest : public testing::Test
{
public:
    explicit CNormalSubStateTest() : normal_mode(1, m_nmMessage)
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
    CNormalSubState_UT normal_mode;
    CNmMessage m_nmMessage;
};

TEST_F(CNormalSubStateTest, onEntry_shallCallRegisterTimer)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).WillOnce(Return(1));
    normal_mode.onEntry();
}

TEST_F(CNormalSubStateTest, onEntry_shallNotCallRegisterTimer)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).Times(0);
    normal_mode.onEntry();
}

TEST_F(CNormalSubStateTest, process_shallReturnFalseWhenTimerIsNotExpired)
{
    bool result = normal_mode.process(false);
    EXPECT_FALSE(result);
}

TEST_F(CNormalSubStateTest, process_shallReturnTrueWhenTimerIsExpired)
{
    normal_mode.m_requestedState = false;
    normal_mode.onTimeOutExpiry();
    bool result = normal_mode.process(true);
    EXPECT_TRUE(result);
}

TEST_F(CNormalSubStateTest, onTimeOutExpiryOnFullCom)
{
    EXPECT_CALL(m_nmMessage, requestSendNmMessage());
    normal_mode.m_requestedState = true;
    normal_mode.onTimeOutExpiry();
}

TEST_F(CNormalSubStateTest, startMsgCycleTimer_shallCallRegisterTimer)
{
    normal_mode.m_timerExpired = true;
    normal_mode.m_timerInitialized = false;
    EXPECT_EQ(normal_mode.m_timerExpired, true);
    EXPECT_EQ(normal_mode.m_timerInitialized, false);

    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).WillOnce(Return(1));
    EXPECT_CALL(s_nmTimer, startTimer(_)).WillOnce(Return(true));
    normal_mode.startMsgCycleTimer();
    EXPECT_EQ(normal_mode.m_timerExpired, false);
    EXPECT_EQ(normal_mode.m_timerInitialized, true);
}

TEST_F(CNormalSubStateTest, startMsgCycleTimer_shallCallStartTimer)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, startTimer(_)).WillOnce(Return(true));
    normal_mode.startMsgCycleTimer();
}

TEST_F(CNormalSubStateTest, startMsgCycleTimer_shallNotCallStartTimer)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, startTimer(_)).Times(0);
    normal_mode.startMsgCycleTimer();
}

TEST_F(CNormalSubStateTest, stopMsgCycleTimer)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).WillOnce(Return(1));
    EXPECT_CALL(s_nmTimer, startTimer(_)).WillOnce(Return(true));
    normal_mode.startMsgCycleTimer();
    EXPECT_EQ(normal_mode.m_timerExpired, false);
    EXPECT_EQ(normal_mode.m_timerInitialized, true);

    EXPECT_CALL(s_nmTimer, stopTimer(_));

    normal_mode.stopMsgCycleTimer();
    EXPECT_EQ(normal_mode.m_timerInitialized, false);
}

TEST_F(CNormalSubStateTest, isMessageCycleTimerStarted_shallReturnTrue)
{
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(true));
    normal_mode.isMessageCycleTimerStarted();
}

TEST_F(CNormalSubStateTest, isMessageCycleTimerStarted_shallReturnFalse)
{
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(false));
    normal_mode.isMessageCycleTimerStarted();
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
