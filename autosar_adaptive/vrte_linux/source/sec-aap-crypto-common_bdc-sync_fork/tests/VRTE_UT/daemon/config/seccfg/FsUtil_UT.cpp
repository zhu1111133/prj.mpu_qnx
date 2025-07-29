#include "gtest/gtest.h"

#include "MockFs.hpp"
#include "config/seccfg/FsUtilImpl.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

TEST(DaemonConfigSeccfgFsUtil, ReadFile)
{
    testing::NiceMock<MockFs> fs;
    config::seccfg::FsUtilImpl fsutil{fs};

    const std::string file{"dummy"};
    std::vector<uint8_t> buf;
    const size_t fileSize{42};

    // stat fails
    EXPECT_CALL(fs, Stat).WillOnce(Return(-1));
    ASSERT_FALSE(fsutil.ReadFile(file, buf));

    EXPECT_CALL(fs, Stat).WillRepeatedly(Invoke([](const char*, struct stat* statbuf) -> int {
        statbuf->st_size = fileSize;
        return 0;
    }));

    // fopen fails
    EXPECT_CALL(fs, Fopen).WillOnce(Return(nullptr));
    ASSERT_FALSE(fsutil.ReadFile(file, buf));

    auto f = std::make_unique<FILE>();
    EXPECT_CALL(fs, Fopen).WillRepeatedly(
        Invoke([&f](const char* filename, const char* mode) -> FILE* { return f.get(); }));

    // fread fails
    EXPECT_CALL(fs, Ferror).WillOnce(Return(1));
    ASSERT_FALSE(fsutil.ReadFile(file, buf));

    EXPECT_CALL(fs, Ferror).WillRepeatedly(Return(0));

    // fread returns less than expected
    EXPECT_CALL(fs, Fread).WillOnce(Return(23));
    ASSERT_FALSE(fsutil.ReadFile(file, buf));

    EXPECT_CALL(fs, Fread).WillRepeatedly(Return(fileSize));

    // success
    ASSERT_TRUE(fsutil.ReadFile(file, buf));
}

TEST(DaemonConfigSeccfgFsUtil, WriteFile)
{
    testing::NiceMock<MockFs> fs;
    config::seccfg::FsUtilImpl fsutil{fs};

    const std::string file{"dummy"};
    const std::vector<uint8_t> buf(42, 1);

    // fopen fails
    EXPECT_CALL(fs, Fopen).WillOnce(Return(nullptr));
    ASSERT_FALSE(fsutil.WriteFile(file, buf));

    auto f = std::make_unique<FILE>();
    EXPECT_CALL(fs, Fopen).WillRepeatedly(
        Invoke([&f](const char* filename, const char* mode) -> FILE* { return f.get(); }));

    // fwrite fails
    EXPECT_CALL(fs, Ferror).WillOnce(Return(1));
    ASSERT_FALSE(fsutil.WriteFile(file, buf));

    EXPECT_CALL(fs, Ferror).WillRepeatedly(Return(0));

    // fwrite returns less than expected
    EXPECT_CALL(fs, Fwrite).WillOnce(Return(23));
    ASSERT_FALSE(fsutil.WriteFile(file, buf));

    EXPECT_CALL(fs, Fwrite).WillRepeatedly(Return(buf.size()));

    // fflush fails
    EXPECT_CALL(fs, Fflush).WillOnce(Return(EOF));
    ASSERT_FALSE(fsutil.WriteFile(file, buf));

    EXPECT_CALL(fs, Fflush).WillRepeatedly(Return(0));

    // success
    ASSERT_TRUE(fsutil.WriteFile(file, buf));
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
