#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private public
#include "RepeatMessageSubState.h"
#undef private
#include "Stubs/nm_timer.h"

using ::testing::_;
using ::testing::Return;

using namespace nm;
namespace nm
{
CNmTimer s_nmTimer;
} // namespace nm

class CRepeatMsgSubState_UT : public CRepeatMsgSubState
{
public:
    CRepeatMsgSubState_UT(const double f_period,
                          const double f_nmImmediateNmCycleTime,
                          const uint32_t f_nmImmediateNmTransmissions,
                          CNmMessage& f_msg) : CRepeatMsgSubState(f_period,
                                                                  f_nmImmediateNmCycleTime,
                                                                  f_nmImmediateNmTransmissions,
                                                                  f_msg)
    {
    }
};

class CRepeatMsgSubStateTest : public testing::Test
{
public:
    explicit CRepeatMsgSubStateTest() : repeat_message(1,
                                                       0.0,
                                                       0,
                                                       nm_message)
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
    CRepeatMsgSubState_UT repeat_message;
    CNmMessage nm_message;
};

TEST_F(CRepeatMsgSubStateTest, initialize_normal)
{
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, startWaitingThread()).Times(1);
    repeat_message.initialize();
}

TEST_F(CRepeatMsgSubStateTest, terminat_normal)
{
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, abortSendingMessage()).Times(1);
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, stopWaitingThread()).Times(1);
    repeat_message.terminate();
}

TEST_F(CRepeatMsgSubStateTest, onEntry_shallCallRegisterTimerWhenTimerIdIsInvalid)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).WillOnce(Return(1));
    EXPECT_CALL(s_nmTimer, startTimer(1)).WillOnce(Return(true));
    EXPECT_CALL(nm_message, requestSendNmMessage()).Times(1);
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, executeSendingMessage()).Times(1);
    repeat_message.onEntry();
}

TEST_F(CRepeatMsgSubStateTest, onEntry_shallStartRepeatMsgTimerWithNetWorkTimerIsValidAndNotRunning)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, startTimer(_)).WillOnce(Return(true));
    EXPECT_CALL(nm_message, requestSendNmMessage()).Times(1);
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, executeSendingMessage()).Times(1);
    repeat_message.onEntry();
}

TEST_F(CRepeatMsgSubStateTest, onEntry_shallStartRepeatMsgTimerWithNetWorkTimerIsValidAndRunning)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, isRunning(_)).WillOnce(Return(true));
    EXPECT_CALL(s_nmTimer, restartTimer(_)).WillOnce(Return(true));
    EXPECT_CALL(nm_message, requestSendNmMessage()).Times(1);
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, executeSendingMessage()).Times(1);
    repeat_message.onEntry();
}


TEST_F(CRepeatMsgSubStateTest, process_shallReturnFalseWhenTimerIsNotExpired)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).WillOnce(Return(1));
    EXPECT_CALL(s_nmTimer, startTimer(1)).WillOnce(Return(true));
    EXPECT_CALL(nm_message, requestSendNmMessage()).Times(1);
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, executeSendingMessage()).Times(1);
    repeat_message.onEntry();

    bool result = repeat_message.process(false);
    EXPECT_FALSE(result);
}

TEST_F(CRepeatMsgSubStateTest, process_shallReturnTrueWhenTimerIsExpiredWithImmediateNotSending)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).WillOnce(Return(1));
    EXPECT_CALL(s_nmTimer, startTimer(1)).WillOnce(Return(true));
    EXPECT_CALL(nm_message, requestSendNmMessage()).Times(1);
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, executeSendingMessage()).Times(1);
    repeat_message.onEntry();

    EXPECT_CALL(s_nmTimer, stopTimer(1));
    repeat_message.onTimeOutExpiry();

    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, isSending()).WillOnce(Return(false));
    bool result = repeat_message.process(true);
    EXPECT_TRUE(result);
}

TEST_F(CRepeatMsgSubStateTest, process_shallReturnTrueWhenTimerIsExpiredWithImmediateSending)
{
    EXPECT_CALL(s_nmTimer, isValidId(_)).WillOnce(Return(false));
    EXPECT_CALL(s_nmTimer, registerTimer(_, _, _, _)).WillOnce(Return(1));
    EXPECT_CALL(s_nmTimer, startTimer(1)).WillOnce(Return(true));
    EXPECT_CALL(nm_message, requestSendNmMessage()).Times(1);
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, executeSendingMessage()).Times(1);
    repeat_message.onEntry();

    EXPECT_CALL(s_nmTimer, stopTimer(1));
    repeat_message.onTimeOutExpiry();

    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, isSending()).WillOnce(Return(true));
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, abortSendingMessage()).Times(1);
    bool result = repeat_message.process(true);
    EXPECT_TRUE(result);
}

TEST_F(CRepeatMsgSubStateTest, isImmediateSendingCompleted_shallReturnFalse)
{
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, isSending()).WillOnce(Return(true));
    bool result = repeat_message.isImmediateSendingCompleted();
    EXPECT_FALSE(result);
}

TEST_F(CRepeatMsgSubStateTest, isImmediateSendingCompleted_shallReturnTrue)
{
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, isSending()).WillOnce(Return(false));
    bool result = repeat_message.isImmediateSendingCompleted();
    EXPECT_TRUE(result);
}

TEST_F(CRepeatMsgSubStateTest, getImmediateSendCounts_shallReturnImmediateSendCounts)
{
    EXPECT_CALL(repeat_message.m_immediateNmMessageSender, getSendCounts()).WillOnce(Return(1));
    uint32_t send_counts = repeat_message.getImmediateSendCounts();
    EXPECT_EQ(send_counts, 1);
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
