#include "gtest/gtest.h"

#include <fcntl.h>

#include "BytesUtil.hpp"
#include "MockFs.hpp"
#include "config/seccfg/fs/Path.hpp"
#include "config/seccfg/fs/impl/Dir.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{
namespace fs
{
namespace test
{

using namespace api::utils;

class DaemonConfigSeccfgFsDir : public ::testing::Test
{
protected:
    NiceMock<MockFs> mFs;
    impl::Dir mDir{mFs};
};

TEST_F(DaemonConfigSeccfgFsDir, Open)
{
    EXPECT_CALL(mFs, Open(_, _)).WillOnce(Return(23));
    ASSERT_TRUE(mDir.Open("foo"));
}

TEST_F(DaemonConfigSeccfgFsDir, Open_OpenFails)
{
    EXPECT_CALL(mFs, Open(_, _)).WillOnce(Return(-1));
    ASSERT_FALSE(mDir.Open("foo"));
}

TEST_F(DaemonConfigSeccfgFsDir, Close)
{
    EXPECT_CALL(mFs, Open(_, _)).WillOnce(Return(23));
    ASSERT_TRUE(mDir.Open("foo"));

    ASSERT_TRUE(mDir.Close());
}

TEST_F(DaemonConfigSeccfgFsDir, Close_WithoutOpen)
{
    ASSERT_TRUE(mDir.Close());
}

TEST_F(DaemonConfigSeccfgFsDir, Close_CloseFails)
{
    EXPECT_CALL(mFs, Open(_, _)).WillOnce(Return(23));
    ASSERT_TRUE(mDir.Open("foo"));

    EXPECT_CALL(mFs, Close).WillRepeatedly(Return(-1));
    ASSERT_FALSE(mDir.Close());
}

TEST_F(DaemonConfigSeccfgFsDir, ReadFile)
{
    const core::String dirPath = "foo";
    const core::String fileName = "bar";
    const auto expectedPath = path::Join(dirPath, fileName);

    ASSERT_TRUE(mDir.Open(dirPath.c_str()));

    constexpr core::Array<uint8_t, 5> expectedData{0, 1, 2, 3, 4};

    EXPECT_CALL(mFs, Stat).WillOnce(
        Invoke([&expectedData, &expectedPath](const char* path, struct stat* statbuf) -> int {
            if (strcmp(expectedPath.c_str(), path) != 0)
            {
                printf("stat: path is wrong");
                return -1;
            }
            memset(statbuf, 0, sizeof(*statbuf));
            statbuf->st_size = expectedData.size();
            return 0;
        }));

    constexpr int fileFd = 23;

    EXPECT_CALL(mFs, Open(_, _))
        .WillOnce(Invoke([&expectedPath](const char* pathname, int flags) -> int {
            if (strcmp(expectedPath.c_str(), pathname) != 0)
            {
                printf("open: path is wrong");
                return -1;
            }
            if (flags != O_RDONLY)
            {
                printf("open: flags are wrong");
                return -1;
            }
            return fileFd;
        }));

    EXPECT_CALL(mFs, Read).WillOnce(
        Invoke([&expectedData](int fd, void* buf, size_t count) -> ssize_t {
            if (fd != fileFd)
            {
                printf("read: fd is wrong");
                return -1;
            }
            memcpy(buf, expectedData.data(), expectedData.size());
            return expectedData.size();
        }));

    core::Vector<uint8_t> data;
    ASSERT_TRUE(mDir.ReadFile(fileName, data));

    ASSERT_EQ(data.size(), expectedData.size());

    ASSERT_TRUE(bytes::eq(data, expectedData)) << "want " << bytes::toHex(expectedData) << "\n"
                                               << "have " << bytes::toHex(data);
}

TEST_F(DaemonConfigSeccfgFsDir, ReadFile_StatFails)
{
    EXPECT_CALL(mFs, Stat).WillOnce(Return(-1));

    core::Vector<uint8_t> data;
    ASSERT_FALSE(mDir.ReadFile("bar", data));

    ASSERT_TRUE(data.empty());
}

TEST_F(DaemonConfigSeccfgFsDir, ReadFile_OpenFails)
{
    constexpr size_t expectedDataSize = 23;
    EXPECT_CALL(mFs, Stat).WillOnce(Invoke([](const char* path, struct stat* statbuf) -> int {
        memset(statbuf, 0, sizeof(*statbuf));
        statbuf->st_size = expectedDataSize;
        return 0;
    }));

    EXPECT_CALL(mFs, Open(_, _)).WillOnce(Return(-1));

    core::Vector<uint8_t> data;
    ASSERT_FALSE(mDir.ReadFile("bar", data));
}

TEST_F(DaemonConfigSeccfgFsDir, ReadFile_ReadFails)
{
    constexpr size_t expectedDataSize = 23;
    EXPECT_CALL(mFs, Stat).WillOnce(Invoke([](const char* path, struct stat* statbuf) -> int {
        memset(statbuf, 0, sizeof(*statbuf));
        statbuf->st_size = expectedDataSize;
        return 0;
    }));

    EXPECT_CALL(mFs, Read).WillOnce(Return(-1));

    core::Vector<uint8_t> data;
    ASSERT_FALSE(mDir.ReadFile("bar", data));
}

TEST_F(DaemonConfigSeccfgFsDir, ReadFile_ShortRead)
{
    constexpr size_t expectedDataSize = 23;

    EXPECT_CALL(mFs, Stat).WillOnce(Invoke([](const char* path, struct stat* statbuf) -> int {
        memset(statbuf, 0, sizeof(*statbuf));
        statbuf->st_size = expectedDataSize;
        return 0;
    }));

    constexpr auto nread = expectedDataSize / 2;
    EXPECT_CALL(mFs, Read).WillOnce(Return(nread));

    core::Vector<uint8_t> data;
    ASSERT_FALSE(mDir.ReadFile("bar", data));
}

TEST_F(DaemonConfigSeccfgFsDir, WriteFile)
{
    const core::String dirPath = "foo";
    const core::String fileName = "bar";
    const auto expectedPath = path::Join(dirPath, fileName);
    const auto expectedTempPath = expectedPath + "_temp";

    constexpr int tempFileFd = 23;
    constexpr int dirFd = 42;

    EXPECT_CALL(mFs, Open(_, _)).WillOnce(Return(dirFd));
    ASSERT_TRUE(mDir.Open(dirPath.c_str()));

    EXPECT_CALL(mFs, Open(_, _, _))
        .WillOnce(Invoke([&expectedTempPath](const char* pathname, int flags, mode_t mode) -> int {
            if (strcmp(expectedTempPath.c_str(), pathname) != 0)
            {
                printf("open: path is wrong");
                return -1;
            }
            if (flags != (O_CREAT | O_WRONLY | O_TRUNC))
            {
                printf("open: flags are wrong");
                return -1;
            }
            if (mode != 0600)
            {
                printf("open: mode is wrong");
                return -1;
            }
            return tempFileFd;
        }));

    std::array<uint8_t, 42> writtenData{};

    EXPECT_CALL(mFs, Write)
        .WillOnce(Invoke([&writtenData](int fd, const void* buf, size_t count) -> ssize_t {
            if (fd != tempFileFd)
            {
                printf("write: fd is wrong");
                return -1;
            }
            if (count > writtenData.size())
            {
                printf("write: count is wrong");
                return -1;
            }
            memcpy(writtenData.data(), buf, count);
            return (ssize_t)count;
        }));

    EXPECT_CALL(mFs, Fsync).WillRepeatedly(Invoke([](int fd) -> int {
        if (fd != tempFileFd)
        {
            printf("fsync: fd is not for temp file");
            return -1;
        }
        return 0;
        return 0;
    }));

    EXPECT_CALL(mFs, Rename)
        .WillRepeatedly(Invoke(
            [&expectedTempPath, &expectedPath](const char* oldpath, const char* newpath) -> int {
                if (strcmp(oldpath, expectedTempPath.c_str()) != 0)
                {
                    printf("rename: oldpath is not for temp file");
                    return -1;
                }
                if (strcmp(newpath, expectedPath.c_str()) != 0)
                {
                    printf("rename: newpath is not for target file");
                    return -1;
                }
                return 0;
            }));

    std::array<uint8_t, 42> data{};
    memset(data.data(), 42, data.size());

    ASSERT_TRUE(mDir.WriteFile(fileName, data));

    ASSERT_EQ(writtenData.size(), data.size());

    ASSERT_TRUE(bytes::eq(writtenData, data)) << "want " << bytes::toHex(data) << "\n"
                                              << "have " << bytes::toHex(writtenData);
}

TEST_F(DaemonConfigSeccfgFsDir, WriteFile_OpenFails)
{
    EXPECT_CALL(mFs, Open(_, _, _)).WillOnce(Return(-1));
    ASSERT_FALSE(mDir.WriteFile("foo", {}));
}

TEST_F(DaemonConfigSeccfgFsDir, WriteFile_WriteFails)
{
    EXPECT_CALL(mFs, Write).WillOnce(Return(-1));
    ASSERT_FALSE(mDir.WriteFile("foo", {}));
}

TEST_F(DaemonConfigSeccfgFsDir, WriteFile_ShortWrite)
{
    const std::array<uint8_t, 42> data{};
    EXPECT_CALL(mFs, Write).WillOnce(Return(data.size() / 2));
    ASSERT_FALSE(mDir.WriteFile("foo", data));
}

TEST_F(DaemonConfigSeccfgFsDir, WriteFile_TempFileFsyncFails)
{
    const std::array<uint8_t, 42> data{};

    EXPECT_CALL(mFs, Write).WillOnce(Return(data.size()));
    EXPECT_CALL(mFs, Fsync).WillOnce(Return(-1));

    ASSERT_FALSE(mDir.WriteFile("foo", data));
}

TEST_F(DaemonConfigSeccfgFsDir, WriteFile_RenameFails)
{
    const std::array<uint8_t, 42> data{};

    EXPECT_CALL(mFs, Write).WillOnce(Return(data.size()));
    EXPECT_CALL(mFs, Rename).WillOnce(Return(-1));

    ASSERT_FALSE(mDir.WriteFile("foo", data));
}

TEST(DaemonConfigSeccfgFsPath, Join)
{
    {
        const auto result = path::Join("a", "b");
        EXPECT_STREQ(result.c_str(), "a/b");
    }

    {
        const auto result = path::Join("a/", "b");
        EXPECT_STREQ(result.c_str(), "a/b");
    }
}

} // namespace test
} // namespace fs
} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
