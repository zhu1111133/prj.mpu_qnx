#include <cstdint>

#include "gtest/gtest.h"

namespace {

constexpr uint8_t UDS_36CMD_INIT_SEQUENCE_ID = 1;
constexpr uint8_t UDS_36CMD_MAX_SEQUENCE_ID = 0xFF;
constexpr uint16_t UDS_36CMD_MAX_RESET_COUNTERS = 642;
constexpr uint8_t UDS_36CMD_MAX_RETRY_COUNTERS = 2;

class DiagProviderCounterTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        resetTransferDataCounter();
        bFirstFrameDataFlg = false;
    }

    void resetTransferDataCounter()
    {
        m_expectedTransferDataSeq = UDS_36CMD_INIT_SEQUENCE_ID;
        m_transferDataTotalResetCounter = 0;
        m_transferDataRetryCounter = 0;
    }

    uint8_t getExpectedTransferDataSeq() const { return m_expectedTransferDataSeq; }

    void incExpectedTransferDataSeq()
    {
        if (m_expectedTransferDataSeq < UDS_36CMD_MAX_SEQUENCE_ID) {
            m_expectedTransferDataSeq++;
        }
        else {
            m_expectedTransferDataSeq = 0;
        }
    }

    uint8_t getTransferDataRetryCounter() const { return m_transferDataRetryCounter; }
    void resetTransferDataRetryCounter() { m_transferDataRetryCounter = 0; }
    void incTransferDataRetryCounter() { m_transferDataRetryCounter++; }
    uint16_t getTransferDataTotalResetCounter() const { return m_transferDataTotalResetCounter; }
    void incTransferDataTotalResetCounter() { m_transferDataTotalResetCounter++; }

    bool judgeDiagTransmittingDataSequence(uint8_t seq)
    {
        bool ret{false};
        const uint16_t totalResetCounter = getTransferDataTotalResetCounter();
        if (totalResetCounter <= UDS_36CMD_MAX_RESET_COUNTERS) {
            const uint8_t expectedTransferDataSeqId = getExpectedTransferDataSeq();
            if (seq == expectedTransferDataSeqId) {
                incExpectedTransferDataSeq();
                resetTransferDataRetryCounter();
                if (seq == UDS_36CMD_MAX_SEQUENCE_ID) {
                    incTransferDataTotalResetCounter();
                }
                ret = true;
            }
            else {
                const uint8_t retryCounter = getTransferDataRetryCounter();
                const uint8_t lastSeq = (expectedTransferDataSeqId > 0
                    ? static_cast<uint8_t>(expectedTransferDataSeqId - 1)
                    : UDS_36CMD_MAX_SEQUENCE_ID);
                if (seq == lastSeq && retryCounter < UDS_36CMD_MAX_RETRY_COUNTERS) {
                    if (!bFirstFrameDataFlg) {
                        incTransferDataRetryCounter();
                        ret = true;
                    }
                    else {
                        bFirstFrameDataFlg = false;
                    }
                }
            }
        }
        return ret;
    }

    uint8_t m_expectedTransferDataSeq{UDS_36CMD_INIT_SEQUENCE_ID};
    uint16_t m_transferDataTotalResetCounter{0};
    uint8_t m_transferDataRetryCounter{0};
    bool bFirstFrameDataFlg{false};
};

// --- resetTransferDataCounter tests ---

TEST_F(DiagProviderCounterTest, ResetSetsInitialValues)
{
    m_expectedTransferDataSeq = 100;
    m_transferDataTotalResetCounter = 50;
    m_transferDataRetryCounter = 2;

    resetTransferDataCounter();

    EXPECT_EQ(getExpectedTransferDataSeq(), UDS_36CMD_INIT_SEQUENCE_ID);
    EXPECT_EQ(getTransferDataTotalResetCounter(), 0u);
    EXPECT_EQ(getTransferDataRetryCounter(), 0u);
}

// --- incExpectedTransferDataSeq tests ---

TEST_F(DiagProviderCounterTest, IncrementSeqFromInitial)
{
    EXPECT_EQ(getExpectedTransferDataSeq(), 1);
    incExpectedTransferDataSeq();
    EXPECT_EQ(getExpectedTransferDataSeq(), 2);
}

TEST_F(DiagProviderCounterTest, IncrementSeqWrapsAtMax)
{
    m_expectedTransferDataSeq = UDS_36CMD_MAX_SEQUENCE_ID;
    incExpectedTransferDataSeq();
    EXPECT_EQ(getExpectedTransferDataSeq(), 0);
}

TEST_F(DiagProviderCounterTest, IncrementSeqBeforeMax)
{
    m_expectedTransferDataSeq = UDS_36CMD_MAX_SEQUENCE_ID - 1;
    incExpectedTransferDataSeq();
    EXPECT_EQ(getExpectedTransferDataSeq(), UDS_36CMD_MAX_SEQUENCE_ID);
}

// --- judgeDiagTransmittingDataSequence tests ---

TEST_F(DiagProviderCounterTest, FirstSequenceAccepted)
{
    EXPECT_TRUE(judgeDiagTransmittingDataSequence(1));
    EXPECT_EQ(getExpectedTransferDataSeq(), 2);
}

TEST_F(DiagProviderCounterTest, SequentialTransmissionSucceeds)
{
    EXPECT_TRUE(judgeDiagTransmittingDataSequence(1));
    EXPECT_TRUE(judgeDiagTransmittingDataSequence(2));
    EXPECT_TRUE(judgeDiagTransmittingDataSequence(3));
    EXPECT_EQ(getExpectedTransferDataSeq(), 4);
}

TEST_F(DiagProviderCounterTest, WrongSequenceRejected)
{
    EXPECT_FALSE(judgeDiagTransmittingDataSequence(5));
}

TEST_F(DiagProviderCounterTest, RetryAfterFirstSuccessAllowed)
{
    EXPECT_TRUE(judgeDiagTransmittingDataSequence(1));
    EXPECT_TRUE(judgeDiagTransmittingDataSequence(1));
    EXPECT_EQ(getTransferDataRetryCounter(), 1u);
}

TEST_F(DiagProviderCounterTest, RetryLimitEnforced)
{
    EXPECT_TRUE(judgeDiagTransmittingDataSequence(1));

    EXPECT_TRUE(judgeDiagTransmittingDataSequence(1));
    EXPECT_TRUE(judgeDiagTransmittingDataSequence(1));
    EXPECT_FALSE(judgeDiagTransmittingDataSequence(1));
}

TEST_F(DiagProviderCounterTest, RetryCounterResetOnNewSeq)
{
    EXPECT_TRUE(judgeDiagTransmittingDataSequence(1));
    EXPECT_TRUE(judgeDiagTransmittingDataSequence(1));
    EXPECT_EQ(getTransferDataRetryCounter(), 1u);

    EXPECT_TRUE(judgeDiagTransmittingDataSequence(2));
    EXPECT_EQ(getTransferDataRetryCounter(), 0u);
}

TEST_F(DiagProviderCounterTest, FirstFrameGuardRejectsFirstRetryAtSeqZero)
{
    bFirstFrameDataFlg = true;
    EXPECT_FALSE(judgeDiagTransmittingDataSequence(0));
    EXPECT_FALSE(bFirstFrameDataFlg);
}

TEST_F(DiagProviderCounterTest, FirstFrameGuardAllowsRetryAfterConsumed)
{
    bFirstFrameDataFlg = true;
    EXPECT_FALSE(judgeDiagTransmittingDataSequence(0));

    EXPECT_TRUE(judgeDiagTransmittingDataSequence(0));
    EXPECT_EQ(getTransferDataRetryCounter(), 1u);
}

TEST_F(DiagProviderCounterTest, TotalResetCounterIncrementedAtMaxSeq)
{
    for (uint8_t i = 1; i != 0; ++i) {
        ASSERT_TRUE(judgeDiagTransmittingDataSequence(i));
    }
    EXPECT_EQ(getTransferDataTotalResetCounter(), 1u);
}

TEST_F(DiagProviderCounterTest, TotalResetCounterOverflowRejectsAll)
{
    m_transferDataTotalResetCounter = UDS_36CMD_MAX_RESET_COUNTERS + 1;
    EXPECT_FALSE(judgeDiagTransmittingDataSequence(1));
}

}  // namespace
