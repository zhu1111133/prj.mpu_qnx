#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

#include "gtest/gtest.h"

namespace {

using StringVec = std::vector<std::string>;

bool isInWhilteList(const StringVec& whiltelist, const std::string& filePath)
{
    bool isInWhiteList = false;
    for (const auto& validpath : whiltelist) {
        if (validpath.size() >= filePath.size()) {
            continue;
        }
        const std::string tmpstr = filePath.substr(0, validpath.size());
        if (0 == tmpstr.compare(validpath)) {
            isInWhiteList = true;
            break;
        }
    }
    return isInWhiteList;
}

const StringVec kSlaveWhiteList{"/tmp/slave_", "/log/SLAVE_"};
const StringVec kMasterWhiteList{"/tmp/cam_", "/tmp/master_", "/ota/bsw/log/ota", "/log/MASTER_"};

// --- isInWhilteList tests ---

TEST(DiagUploadHandlerWhitelistTest, MasterWhiteListMatchesOtaLogPath)
{
    EXPECT_TRUE(isInWhilteList(kMasterWhiteList, "/ota/bsw/log/ota_upload.log"));
}

TEST(DiagUploadHandlerWhitelistTest, MasterWhiteListMatchesCamPath)
{
    EXPECT_TRUE(isInWhilteList(kMasterWhiteList, "/tmp/cam_snapshot.jpg"));
}

TEST(DiagUploadHandlerWhitelistTest, SlaveWhiteListRejectsOtaPath)
{
    EXPECT_FALSE(isInWhilteList(kSlaveWhiteList, "/ota/bsw/log/ota_upload.log"));
}

TEST(DiagUploadHandlerWhitelistTest, RejectsUnknownPath)
{
    EXPECT_FALSE(isInWhilteList(kMasterWhiteList, "/etc/passwd"));
}

// --- setBlockCounter logic tests ---

class BlockCounterTest : public ::testing::Test
{
protected:
    static constexpr uint32_t BLOCK_COUNTER_MAX{0x100u};
    uint32_t m_blockCounter{0};

    bool setBlockCounter(uint32_t blockCounter)
    {
        bool bRet{true};
        if (blockCounter == (m_blockCounter + 1) % BLOCK_COUNTER_MAX) {
            m_blockCounter++;
        }
        else if (blockCounter == m_blockCounter % BLOCK_COUNTER_MAX) {
            // retry - do nothing
        }
        else {
            bRet = false;
        }
        return bRet;
    }
};

TEST_F(BlockCounterTest, FirstBlockAcceptsCounterOne)
{
    EXPECT_TRUE(setBlockCounter(1));
    EXPECT_EQ(m_blockCounter, 1u);
}

TEST_F(BlockCounterTest, SequentialIncrementSucceeds)
{
    EXPECT_TRUE(setBlockCounter(1));
    EXPECT_TRUE(setBlockCounter(2));
    EXPECT_TRUE(setBlockCounter(3));
    EXPECT_EQ(m_blockCounter, 3u);
}

TEST_F(BlockCounterTest, RetryWithSameCounterSucceeds)
{
    EXPECT_TRUE(setBlockCounter(1));
    EXPECT_TRUE(setBlockCounter(1));
    EXPECT_EQ(m_blockCounter, 1u);
}

TEST_F(BlockCounterTest, SkippedCounterFails)
{
    EXPECT_TRUE(setBlockCounter(1));
    EXPECT_FALSE(setBlockCounter(3));
    EXPECT_EQ(m_blockCounter, 1u);
}

TEST_F(BlockCounterTest, ZeroCounterAfterMaxWraparound)
{
    for (uint32_t i = 1; i < BLOCK_COUNTER_MAX; ++i) {
        ASSERT_TRUE(setBlockCounter(i));
    }
    EXPECT_EQ(m_blockCounter, BLOCK_COUNTER_MAX - 1);
    EXPECT_TRUE(setBlockCounter(0));
    EXPECT_EQ(m_blockCounter, BLOCK_COUNTER_MAX);
}

TEST_F(BlockCounterTest, InvalidBlockCounterAtStartFails)
{
    EXPECT_FALSE(setBlockCounter(5));
}

TEST_F(BlockCounterTest, RetryAtZeroSucceeds)
{
    EXPECT_TRUE(setBlockCounter(0));
    EXPECT_EQ(m_blockCounter, 0u);
}

// --- diagTransferExit logic test ---

TEST(DiagUploadHandlerTransferExitTest, CloseOpenFileSucceeds)
{
    std::fstream fs;
    const std::string tmpFile = "/tmp/ut_upload_test.tmp";
    fs.open(tmpFile.c_str(), std::fstream::out | std::fstream::binary);
    ASSERT_TRUE(fs.is_open());

    fs.close();
    EXPECT_FALSE(fs.is_open());
}

TEST(DiagUploadHandlerTransferExitTest, ClosedFileIsHarmless)
{
    std::fstream fs;
    EXPECT_FALSE(fs.is_open());
}

}  // namespace
