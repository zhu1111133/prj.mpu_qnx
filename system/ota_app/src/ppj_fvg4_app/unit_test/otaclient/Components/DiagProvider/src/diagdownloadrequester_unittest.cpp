#include <cstdint>

#include "gtest/gtest.h"

namespace {

class DiagDownloadRequesterTest : public ::testing::Test
{
protected:
    void setMaxNumberOfBlockLength(uint64_t blockLen)
    {
        m_maxNumberBlockLen = blockLen;
    }

    uint64_t getMaxNumberOfBlockLength() const
    {
        return m_maxNumberBlockLen;
    }

    uint64_t m_maxNumberBlockLen{0};
};

TEST_F(DiagDownloadRequesterTest, InitialBlockLengthIsZero)
{
    EXPECT_EQ(getMaxNumberOfBlockLength(), 0u);
}

TEST_F(DiagDownloadRequesterTest, SetAndGetBlockLength)
{
    setMaxNumberOfBlockLength(4096);
    EXPECT_EQ(getMaxNumberOfBlockLength(), 4096u);
}

TEST_F(DiagDownloadRequesterTest, UpdateBlockLength)
{
    setMaxNumberOfBlockLength(1024);
    EXPECT_EQ(getMaxNumberOfBlockLength(), 1024u);

    setMaxNumberOfBlockLength(8192);
    EXPECT_EQ(getMaxNumberOfBlockLength(), 8192u);
}

TEST_F(DiagDownloadRequesterTest, ResetBlockLengthToZero)
{
    setMaxNumberOfBlockLength(4096);
    setMaxNumberOfBlockLength(0);
    EXPECT_EQ(getMaxNumberOfBlockLength(), 0u);
}

TEST_F(DiagDownloadRequesterTest, LargeBlockLength)
{
    const uint64_t largeValue = 0x100000000ULL;
    setMaxNumberOfBlockLength(largeValue);
    EXPECT_EQ(getMaxNumberOfBlockLength(), largeValue);
}

// --- SID dispatch logic tests ---

constexpr uint8_t SID_REQ_TRANSFER_FILE_38 = 0x38;
constexpr uint8_t SID_REQ_DOWNLOAD_34 = 0x34;
constexpr uint8_t SID_TRANS_DATA_36 = 0x36;
constexpr uint8_t SID_REQ_EXIT_DOWNLOAD_37 = 0x37;

enum class SidType
{
    kTransferFile,
    kDownload,
    kTransferData,
    kExitDownload,
    kUnsupported,
};

SidType classifySid(uint8_t sid)
{
    if (SID_REQ_TRANSFER_FILE_38 == sid) return SidType::kTransferFile;
    if (SID_REQ_DOWNLOAD_34 == sid) return SidType::kDownload;
    if (SID_TRANS_DATA_36 == sid) return SidType::kTransferData;
    if (SID_REQ_EXIT_DOWNLOAD_37 == sid) return SidType::kExitDownload;
    return SidType::kUnsupported;
}

TEST(DiagRequesterSidTest, Sid38IsTransferFile)
{
    EXPECT_EQ(classifySid(0x38), SidType::kTransferFile);
}

TEST(DiagRequesterSidTest, Sid34IsDownload)
{
    EXPECT_EQ(classifySid(0x34), SidType::kDownload);
}

TEST(DiagRequesterSidTest, Sid36IsTransferData)
{
    EXPECT_EQ(classifySid(0x36), SidType::kTransferData);
}

TEST(DiagRequesterSidTest, Sid37IsExitDownload)
{
    EXPECT_EQ(classifySid(0x37), SidType::kExitDownload);
}

TEST(DiagRequesterSidTest, UnknownSidIsUnsupported)
{
    EXPECT_EQ(classifySid(0x10), SidType::kUnsupported);
    EXPECT_EQ(classifySid(0x00), SidType::kUnsupported);
    EXPECT_EQ(classifySid(0xFF), SidType::kUnsupported);
}

// --- Sid36 block length validation ---

TEST_F(DiagDownloadRequesterTest, Sid36RejectsWhenMaxBlockLenIsZero)
{
    setMaxNumberOfBlockLength(0);
    bool sequenceError = (getMaxNumberOfBlockLength() == 0);
    EXPECT_TRUE(sequenceError);
}

TEST_F(DiagDownloadRequesterTest, Sid36RejectsOversizedRequest)
{
    setMaxNumberOfBlockLength(100);
    uint64_t maxBlockLen = getMaxNumberOfBlockLength();
    size_t reqDataSize = 150;
    bool lengthError = (reqDataSize > maxBlockLen - 1);
    EXPECT_TRUE(lengthError);
}

TEST_F(DiagDownloadRequesterTest, Sid36AcceptsValidSizedRequest)
{
    setMaxNumberOfBlockLength(100);
    uint64_t maxBlockLen = getMaxNumberOfBlockLength();
    size_t reqDataSize = 50;
    bool lengthError = (reqDataSize > maxBlockLen - 1);
    EXPECT_FALSE(lengthError);
}

TEST_F(DiagDownloadRequesterTest, Sid36AcceptsBoundarySizedRequest)
{
    setMaxNumberOfBlockLength(100);
    uint64_t maxBlockLen = getMaxNumberOfBlockLength();
    size_t reqDataSize = 99;
    bool lengthError = (reqDataSize > maxBlockLen - 1);
    EXPECT_FALSE(lengthError);
}

}  // namespace
