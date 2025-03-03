
#include <gtest/gtest.h>

#define private public
#define final
#include <ImmediateNmMessageSender.h>
#undef final
#undef private
#include <chrono>

using namespace ::testing;

using namespace nm;

#define ZERO_IMMDIATE_INTERVAL  0.0
#define IMMDIATE_INTERVAL       0.01
#define IMMDIATE_LONG_INTERVAL  0.1
#define SEND_COUNT              3

class CImmediateNmMessageSender_UT : public CImmediateNmMessageSender
{
public:
    CImmediateNmMessageSender_UT(double f_interval,
                                 uint32_t f_count,
                                 CNmMessage& f_nmMessage) : CImmediateNmMessageSender(f_interval,
                                                                                      f_count,
                                                                                      f_nmMessage)
    {
    }
};

class CImmediateNmMessageSenderTest : public testing::Test
{
public:
    explicit CImmediateNmMessageSenderTest() : m_immSender(IMMDIATE_INTERVAL,
                                                           SEND_COUNT,
                                                           m_nmMsg)
    {
    }

	virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
    }

    CImmediateNmMessageSender_UT m_immSender;
    CNmMessage m_nmMsg;
};

TEST_F(CImmediateNmMessageSenderTest, start_stop_WaitingThread_normal)
{
    // Start process
    m_immSender.startWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRequested);
    EXPECT_FALSE(m_immSender.m_isCanceled);
    EXPECT_TRUE(m_immSender.m_isRunning);
    // Post process
    m_immSender.stopWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
}

TEST_F(CImmediateNmMessageSenderTest, start_stop_WaitingThread_normalWith_executeSendingMessage)
{
    EXPECT_CALL(m_nmMsg,requestSendNmMessage()).Times(AtLeast(3));
    // Start process
    m_immSender.startWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRequested);
    EXPECT_FALSE(m_immSender.m_isCanceled);
    EXPECT_TRUE(m_immSender.m_isRunning);
    m_immSender.executeSendingMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    // Post process
    m_immSender.stopWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
}

TEST_F(CImmediateNmMessageSenderTest, start_stop_WaitingThread_normalWith_executeSendingMessageAbort)
{
    EXPECT_CALL(m_nmMsg,requestSendNmMessage()).Times(AtLeast(0));
    // Start process
    m_immSender.startWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRequested);
    EXPECT_FALSE(m_immSender.m_isCanceled);
    EXPECT_TRUE(m_immSender.m_isRunning);
    m_immSender.executeSendingMessage();
    // Abort process
    m_immSender.abortSendingMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    // Post process
    m_immSender.stopWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
}

TEST_F(CImmediateNmMessageSenderTest, start_stop_WaitingThread_joinableReteunsFalse)
{
    // Start process
    m_immSender.startWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRequested);
    EXPECT_FALSE(m_immSender.m_isCanceled);
    EXPECT_TRUE(m_immSender.m_isRunning);
    // Post process
    m_immSender.stopWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
    // Post process (joinable reteuns false)
    m_immSender.m_isRunning = true;
    m_immSender.stopWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
}

TEST_F(CImmediateNmMessageSenderTest, startWaitingThread_alreadyStarted)
{
    m_immSender.m_isRunning = true;
    m_immSender.startWaitingThread();
    EXPECT_TRUE(m_immSender.m_isRunning);
}

TEST_F(CImmediateNmMessageSenderTest, start_stop_WaitingThread_alreadyStoped)
{
    // Start process
    m_immSender.startWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRequested);
    EXPECT_FALSE(m_immSender.m_isCanceled);
    EXPECT_TRUE(m_immSender.m_isRunning);
    // Post process
    m_immSender.stopWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
    // Post process (already stoped)
    m_immSender.stopWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
}

TEST_F(CImmediateNmMessageSenderTest, executeSendingMessage_normal)
{
    // Start process
    m_immSender.startWaitingThread();
    // Execute
    m_immSender.executeSendingMessage();
    // Post process
    m_immSender.stopWaitingThread();
}

TEST_F(CImmediateNmMessageSenderTest, abortSendingMessage_normal)
{
    m_immSender.abortSendingMessage();
    EXPECT_TRUE(m_immSender.m_isCanceled);
}

TEST_F(CImmediateNmMessageSenderTest, isSending_normal)
{
    bool result = m_immSender.isSending();
    EXPECT_FALSE(result);
}

TEST_F(CImmediateNmMessageSenderTest, getSendCounts_normal)
{
    uint32_t counts = m_immSender.getSendCounts();
    EXPECT_EQ(counts, SEND_COUNT);
}

TEST_F(CImmediateNmMessageSenderTest, sendNmMessage_normal)
{
    EXPECT_CALL(m_nmMsg,requestSendNmMessage()).Times(1);
    m_immSender.sendNmMessage();
}

TEST_F(CImmediateNmMessageSenderTest, cancellableSleep_normal)
{
    m_immSender.m_isCanceled = false;
    bool result = m_immSender.cancellableSleep(1.0);
    EXPECT_TRUE(result);
}

TEST_F(CImmediateNmMessageSenderTest, cancellableSleep_canceled)
{
    m_immSender.m_isCanceled = true;
    bool result = m_immSender.cancellableSleep(1.0);
    EXPECT_FALSE(result);
}

class CImmediateNmMessageSenderTestLongIV : public testing::Test
{
public:
    explicit CImmediateNmMessageSenderTestLongIV() : m_immSender(IMMDIATE_LONG_INTERVAL,
                                                                 SEND_COUNT,
                                                                 m_nmMsg)
    {
    }

	virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
    }

    CImmediateNmMessageSender_UT m_immSender;
    CNmMessage m_nmMsg;
};

TEST_F(CImmediateNmMessageSenderTestLongIV, start_stop_WaitingThread_LIV_normalWith_executeSendingMessageAbort)
{
    EXPECT_CALL(m_nmMsg,requestSendNmMessage()).Times(AtLeast(0));
    // Start process
    m_immSender.startWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRequested);
    EXPECT_FALSE(m_immSender.m_isCanceled);
    EXPECT_TRUE(m_immSender.m_isRunning);
    m_immSender.executeSendingMessage();
    // Abort process
    m_immSender.abortSendingMessage();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    // Post process
    m_immSender.stopWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
}

TEST_F(CImmediateNmMessageSenderTestLongIV, start_stop_WaitingThread_LIV_normalWith_executeSendingMessage)
{
    EXPECT_CALL(m_nmMsg,requestSendNmMessage()).Times(AtLeast(0));
    // Start process
    m_immSender.startWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRequested);
    EXPECT_FALSE(m_immSender.m_isCanceled);
    EXPECT_TRUE(m_immSender.m_isRunning);
    m_immSender.executeSendingMessage();
    // Update m_nmImmediateNmCycleTime
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    // Post process
    m_immSender.stopWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
}


class CImmediateNmMessageSenderTestZeroIV : public testing::Test
{
public:
    explicit CImmediateNmMessageSenderTestZeroIV() : m_immSender(ZERO_IMMDIATE_INTERVAL,
                                                                 SEND_COUNT,
                                                                 m_nmMsg)
    {
    }

	virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
    }

    CImmediateNmMessageSender_UT m_immSender;
    CNmMessage m_nmMsg;
};

TEST_F(CImmediateNmMessageSenderTestZeroIV, start_stop_WaitingThread_ZeroIV_normalWith_executeSendingMessage)
{
    EXPECT_CALL(m_nmMsg,requestSendNmMessage()).Times(AtLeast(0));
    // Start process
    m_immSender.startWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRequested);
    EXPECT_FALSE(m_immSender.m_isCanceled);
    EXPECT_TRUE(m_immSender.m_isRunning);
    m_immSender.executeSendingMessage();
    // Update m_nmImmediateNmCycleTime
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    // Post process
    m_immSender.stopWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
}


class CImmediateNmMessageSenderTestZero : public testing::Test
{
public:
    explicit CImmediateNmMessageSenderTestZero() : m_immSender(IMMDIATE_INTERVAL,
                                                               0,
                                                               m_nmMsg)
    {
    }

	virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
    }

    CImmediateNmMessageSender_UT m_immSender;
    CNmMessage m_nmMsg;
};

TEST_F(CImmediateNmMessageSenderTestZero, startWaitingThread_DoNotWork)
{
    m_immSender.startWaitingThread();
    EXPECT_FALSE(m_immSender.m_isRunning);
}

TEST_F(CImmediateNmMessageSenderTestZero, stopWaitingThread_DoNotWork)
{
    m_immSender.m_isRunning = true;
    m_immSender.stopWaitingThread();
    EXPECT_TRUE(m_immSender.m_isRunning);
}

TEST_F(CImmediateNmMessageSenderTestZero, executeSendingMessage_DoNotWork)
{
    EXPECT_CALL( m_nmMsg, requestSendNmMessage()).Times(0);
    m_immSender.executeSendingMessage();
}

TEST_F(CImmediateNmMessageSenderTestZero, abortSendingMessage_DoNotWork)
{
    m_immSender.m_isCanceled = false;
    m_immSender.abortSendingMessage();
    EXPECT_FALSE(m_immSender.m_isCanceled);
}

TEST_F(CImmediateNmMessageSenderTestZero, isSending_DoNotWork)
{
    m_immSender.m_isRequested = true;
    m_immSender.m_isExecuting = true;
    bool result = m_immSender.isSending();
    EXPECT_FALSE(result);
}

TEST_F(CImmediateNmMessageSenderTestZero, getSendCounts_normal)
{
    uint32_t counts = m_immSender.getSendCounts();
    EXPECT_EQ(counts, 0);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

