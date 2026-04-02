#include <cstdint>

#include "gtest/gtest.h"

namespace {

enum class DiagHanderRequestSequence : uint8_t
{
    kStateInit = 0x00,
    kStateReqTrasferFile = 0x01,
    kStateTransferData = 0x02,
    kStateReqExitDownload = 0x03,
    kStateUnkown = 0x04,
};

constexpr size_t SID_36_MINIUM_DATA_LENGTH_DOWNLOAD = 3;

class DiagResumeHandlerStateTest : public ::testing::Test
{
protected:
    DiagHanderRequestSequence m_diagRequestSeq{DiagHanderRequestSequence::kStateInit};

    struct TransferDataInput {
        size_t payloadSize;
        uint8_t blockSequenceCounter;
    };

    enum class TransferDataResult {
        kOk,
        kLengthError,
        kSequenceError,
    };

    TransferDataResult simulateTransferData(const TransferDataInput& input)
    {
        if (input.payloadSize < SID_36_MINIUM_DATA_LENGTH_DOWNLOAD) {
            return TransferDataResult::kLengthError;
        }

        if (m_diagRequestSeq == DiagHanderRequestSequence::kStateReqTrasferFile ||
            m_diagRequestSeq == DiagHanderRequestSequence::kStateTransferData) {
            m_diagRequestSeq = DiagHanderRequestSequence::kStateTransferData;
            return TransferDataResult::kOk;
        }

        m_diagRequestSeq = DiagHanderRequestSequence::kStateInit;
        return TransferDataResult::kSequenceError;
    }

    enum class TransferExitResult {
        kOk,
        kLengthError,
        kSequenceError,
    };

    TransferExitResult simulateTransferExit(uint64_t size)
    {
        if (m_diagRequestSeq == DiagHanderRequestSequence::kStateReqTrasferFile ||
            m_diagRequestSeq == DiagHanderRequestSequence::kStateTransferData) {
            if (size != 0) {
                return TransferExitResult::kLengthError;
            }
            m_diagRequestSeq = DiagHanderRequestSequence::kStateReqExitDownload;
            return TransferExitResult::kOk;
        }
        return TransferExitResult::kSequenceError;
    }
};

// --- Resume handler state flow tests (same state machine as download handler) ---

TEST_F(DiagResumeHandlerStateTest, TransferDataRejectsAtInitState)
{
    TransferDataInput input{10, 1};
    EXPECT_EQ(simulateTransferData(input), TransferDataResult::kSequenceError);
}

TEST_F(DiagResumeHandlerStateTest, TransferDataAcceptsAfterResumeFile)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    TransferDataInput input{10, 1};
    EXPECT_EQ(simulateTransferData(input), TransferDataResult::kOk);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateTransferData);
}

TEST_F(DiagResumeHandlerStateTest, TransferDataRejectsShortPayload)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    TransferDataInput input{1, 1};
    EXPECT_EQ(simulateTransferData(input), TransferDataResult::kLengthError);
}

TEST_F(DiagResumeHandlerStateTest, ConsecutiveTransferDataSucceeds)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    for (uint8_t i = 1; i <= 5; ++i) {
        TransferDataInput input{100, i};
        EXPECT_EQ(simulateTransferData(input), TransferDataResult::kOk);
    }
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateTransferData);
}

TEST_F(DiagResumeHandlerStateTest, TransferExitAfterDataSucceeds)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateTransferData;
    EXPECT_EQ(simulateTransferExit(0), TransferExitResult::kOk);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(DiagResumeHandlerStateTest, TransferExitRejectsNonZeroSizeAfterTransfer)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateTransferData;
    EXPECT_EQ(simulateTransferExit(42), TransferExitResult::kLengthError);
}

TEST_F(DiagResumeHandlerStateTest, TransferExitRejectsAtInit)
{
    EXPECT_EQ(simulateTransferExit(0), TransferExitResult::kSequenceError);
}

TEST_F(DiagResumeHandlerStateTest, FullResumeFlowSucceeds)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;

    TransferDataInput data{200, 1};
    EXPECT_EQ(simulateTransferData(data), TransferDataResult::kOk);

    EXPECT_EQ(simulateTransferExit(0), TransferExitResult::kOk);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(DiagResumeHandlerStateTest, TransferExitDirectlyAfterResumeFileSucceeds)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    EXPECT_EQ(simulateTransferExit(0), TransferExitResult::kOk);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(DiagResumeHandlerStateTest, TransferDataAfterExitRejected)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqExitDownload;
    TransferDataInput input{10, 1};
    EXPECT_EQ(simulateTransferData(input), TransferDataResult::kSequenceError);
}

}  // namespace
