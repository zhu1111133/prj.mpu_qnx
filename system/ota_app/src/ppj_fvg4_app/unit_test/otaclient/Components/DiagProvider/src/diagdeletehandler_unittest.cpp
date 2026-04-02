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
const StringVec kMasterWhiteList{"/tmp/cam_", "/tmp/master_", "/log/MASTER_"};

TEST(DiagDeleteHandlerTest, SlaveWhiteListMatchesTmpSlavePath)
{
    EXPECT_TRUE(isInWhilteList(kSlaveWhiteList, "/tmp/slave_file.bin"));
}

TEST(DiagDeleteHandlerTest, SlaveWhiteListMatchesLogSlavePath)
{
    EXPECT_TRUE(isInWhilteList(kSlaveWhiteList, "/log/SLAVE_debug.log"));
}

TEST(DiagDeleteHandlerTest, SlaveWhiteListRejectsNonMatchingPath)
{
    EXPECT_FALSE(isInWhilteList(kSlaveWhiteList, "/home/user/file.txt"));
}

TEST(DiagDeleteHandlerTest, MasterWhiteListMatchesCamPath)
{
    EXPECT_TRUE(isInWhilteList(kMasterWhiteList, "/tmp/cam_image.raw"));
}

TEST(DiagDeleteHandlerTest, MasterWhiteListMatchesMasterPath)
{
    EXPECT_TRUE(isInWhilteList(kMasterWhiteList, "/tmp/master_config.json"));
}

TEST(DiagDeleteHandlerTest, MasterWhiteListMatchesLogMasterPath)
{
    EXPECT_TRUE(isInWhilteList(kMasterWhiteList, "/log/MASTER_trace.txt"));
}

TEST(DiagDeleteHandlerTest, MasterWhiteListRejectsNonMatchingPath)
{
    EXPECT_FALSE(isInWhilteList(kMasterWhiteList, "/var/data/output.dat"));
}

TEST(DiagDeleteHandlerTest, RejectsPathShorterThanOrEqualToWhiteListEntry)
{
    EXPECT_FALSE(isInWhilteList(kSlaveWhiteList, "/tmp/slave"));
    EXPECT_FALSE(isInWhilteList(kSlaveWhiteList, "/tmp/slav"));
}

TEST(DiagDeleteHandlerTest, RejectsExactWhiteListEntry)
{
    EXPECT_FALSE(isInWhilteList(kSlaveWhiteList, "/tmp/slave_"));
}

TEST(DiagDeleteHandlerTest, RejectsEmptyPath)
{
    EXPECT_FALSE(isInWhilteList(kSlaveWhiteList, ""));
}

TEST(DiagDeleteHandlerTest, RejectsWhenWhiteListIsEmpty)
{
    StringVec emptyList{};
    EXPECT_FALSE(isInWhilteList(emptyList, "/tmp/slave_file.bin"));
}

TEST(DiagDeleteHandlerTest, PartialPrefixMismatchIsRejected)
{
    EXPECT_FALSE(isInWhilteList(kSlaveWhiteList, "/tmp/slavex_file.bin"));
}

TEST(DiagDeleteHandlerTest, CaseSensitiveMatching)
{
    EXPECT_FALSE(isInWhilteList(kSlaveWhiteList, "/tmp/Slave_file.bin"));
    EXPECT_FALSE(isInWhilteList(kSlaveWhiteList, "/TMP/slave_file.bin"));
}

TEST(DiagDeleteHandlerTest, FirstMatchReturnsTrue)
{
    StringVec list{"/a/", "/b/"};
    EXPECT_TRUE(isInWhilteList(list, "/a/file.txt"));
    EXPECT_TRUE(isInWhilteList(list, "/b/file.txt"));
}

}  // namespace
