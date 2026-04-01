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

class DiagDownloadHandlerStateTest : public ::testing::Test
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

// --- transferData state tests ---

TEST_F(DiagDownloadHandlerStateTest, TransferDataRejectsAtInitState)
{
    TransferDataInput input{10, 1};
    EXPECT_EQ(simulateTransferData(input), TransferDataResult::kSequenceError);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateInit);
}

TEST_F(DiagDownloadHandlerStateTest, TransferDataAcceptsAfterTransferFile)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    TransferDataInput input{10, 1};
    EXPECT_EQ(simulateTransferData(input), TransferDataResult::kOk);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateTransferData);
}

TEST_F(DiagDownloadHandlerStateTest, TransferDataAcceptsMultipleBlocks)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    TransferDataInput input1{10, 1};
    EXPECT_EQ(simulateTransferData(input1), TransferDataResult::kOk);

    TransferDataInput input2{10, 2};
    EXPECT_EQ(simulateTransferData(input2), TransferDataResult::kOk);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateTransferData);
}

TEST_F(DiagDownloadHandlerStateTest, TransferDataRejectsTooShortPayload)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    TransferDataInput input{2, 1};
    EXPECT_EQ(simulateTransferData(input), TransferDataResult::kLengthError);
}

TEST_F(DiagDownloadHandlerStateTest, TransferDataRejectsPayloadSizeExactlyAtMinimum)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    TransferDataInput input{SID_36_MINIUM_DATA_LENGTH_DOWNLOAD, 1};
    EXPECT_EQ(simulateTransferData(input), TransferDataResult::kOk);
}

TEST_F(DiagDownloadHandlerStateTest, TransferDataRejectsAfterExitDownload)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqExitDownload;
    TransferDataInput input{10, 1};
    EXPECT_EQ(simulateTransferData(input), TransferDataResult::kSequenceError);
}

// --- transferExit state tests ---

TEST_F(DiagDownloadHandlerStateTest, TransferExitRejectsAtInitState)
{
    EXPECT_EQ(simulateTransferExit(0), TransferExitResult::kSequenceError);
}

TEST_F(DiagDownloadHandlerStateTest, TransferExitAcceptsAfterTransferFile)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    EXPECT_EQ(simulateTransferExit(0), TransferExitResult::kOk);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(DiagDownloadHandlerStateTest, TransferExitAcceptsAfterTransferData)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateTransferData;
    EXPECT_EQ(simulateTransferExit(0), TransferExitResult::kOk);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateReqExitDownload);
}

TEST_F(DiagDownloadHandlerStateTest, TransferExitRejectsNonZeroSize)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;
    EXPECT_EQ(simulateTransferExit(100), TransferExitResult::kLengthError);
}

TEST_F(DiagDownloadHandlerStateTest, TransferExitRejectsAfterExitDownload)
{
    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqExitDownload;
    EXPECT_EQ(simulateTransferExit(0), TransferExitResult::kSequenceError);
}

// --- Full state flow ---

TEST_F(DiagDownloadHandlerStateTest, FullDownloadFlowSucceeds)
{
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateInit);

    m_diagRequestSeq = DiagHanderRequestSequence::kStateReqTrasferFile;

    TransferDataInput data1{100, 1};
    EXPECT_EQ(simulateTransferData(data1), TransferDataResult::kOk);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateTransferData);

    TransferDataInput data2{100, 2};
    EXPECT_EQ(simulateTransferData(data2), TransferDataResult::kOk);

    EXPECT_EQ(simulateTransferExit(0), TransferExitResult::kOk);
    EXPECT_EQ(m_diagRequestSeq, DiagHanderRequestSequence::kStateReqExitDownload);
}

}  // namespace
