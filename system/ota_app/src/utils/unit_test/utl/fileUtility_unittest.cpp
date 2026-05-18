#include <fstream>
#include <sys/stat.h>
#include <unistd.h>

#include "gtest/gtest.h"
#include "fileUtility.hpp"


namespace {

using bosch::bsw::swupdate::utl::fileGetSize;
using bosch::bsw::swupdate::utl::fileExists;
using bosch::bsw::swupdate::utl::dirExists;
using bosch::bsw::swupdate::utl::createDir;
using bosch::bsw::swupdate::utl::fileGetDir;
using bosch::bsw::swupdate::utl::fileGetName;
using bosch::bsw::swupdate::utl::createPath;
using bosch::bsw::swupdate::utl::File;
using bosch::bsw::swupdate::utl::FileType;
using bosch::bsw::swupdate::utl::deleteFile;
using bosch::bsw::swupdate::utl::getCurrentPath;
using bosch::bsw::swupdate::utl::unLockFile;

class FileUtilityTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        testDir = "/tmp/fileUtility_test";
        mkdir(testDir.c_str(), 0777);
    }

    void TearDown() override
    {
        rmdir(testDir.c_str());
    }

    std::string testDir;
};

TEST_F(FileUtilityTest, FileGetSizeReturnsCorrectSize)
{
    const std::string testFile = testDir + "/test_size.txt";
    const std::string content = "Hello";

    std::ofstream ofs(testFile);
    ofs << content;
    ofs.close();

    const auto size = fileGetSize(testFile);
    EXPECT_EQ(size, content.size());

    remove(testFile.c_str());
}

TEST_F(FileUtilityTest, FileExistsReturnsTrueForExistingFile)
{
    const std::string testFile = testDir + "/exists.txt";
    std::ofstream ofs(testFile);
    ofs << "test";
    ofs.close();

    EXPECT_TRUE(fileExists(testFile));

    remove(testFile.c_str());
}

TEST_F(FileUtilityTest, FileExistsReturnsFalseForNonExistentFile)
{
    EXPECT_FALSE(fileExists("/non/existent/file.txt"));
}

TEST_F(FileUtilityTest, DirExistsReturnsTrueForExistingDir)
{
    EXPECT_TRUE(dirExists(testDir));
}

TEST_F(FileUtilityTest, CreateDirCreatesDirectorySuccessfully)
{
    const std::string newDir = testDir + "/new_dir";
    EXPECT_TRUE(createDir(newDir));
    EXPECT_TRUE(dirExists(newDir));

    rmdir(newDir.c_str());
}

TEST_F(FileUtilityTest, FileGetDirExtractsDirectoryPath)
{
    EXPECT_EQ(fileGetDir("/path/to/file.txt"), "/path/to");
    EXPECT_EQ(fileGetDir("/file.txt"), "/");
}

TEST_F(FileUtilityTest, FileGetNameExtractsFileName)
{
    EXPECT_EQ(fileGetName("/path/to/file.txt"), "file.txt");
    EXPECT_EQ(fileGetName("/file.txt"), "file.txt");
}

TEST_F(FileUtilityTest, FileClassConstructorSetsPathAndType)
{
    const std::string path = "/test/path/file.txt";
    File file(path, FileType::kFile);

    EXPECT_EQ(file.getPath(), path);
    EXPECT_TRUE(file.isFile());
    EXPECT_FALSE(file.isDirectory());
}

TEST_F(FileUtilityTest, GetCurrentPathReturnsValidPath)
{
    const auto path = getCurrentPath();
    EXPECT_FALSE(path.empty());
}

TEST_F(FileUtilityTest, FileGetSizeEmptyFilenameReturnsZero)
{
    EXPECT_EQ(fileGetSize(""), 0U);
}

TEST_F(FileUtilityTest, FileExistsEmptyFilenameReturnsFalse)
{
    EXPECT_FALSE(fileExists(""));
}

TEST_F(FileUtilityTest, FileGetDirEmptyOrTrailingSlash)
{
    EXPECT_EQ(fileGetDir(""), "");
    EXPECT_EQ(fileGetDir("/path/to/dir/"), "/path/to/dir/");
}

TEST_F(FileUtilityTest, FileGetDirNoSlash)
{
    EXPECT_EQ(fileGetDir("filename.txt"), "filename.txt");
}

TEST_F(FileUtilityTest, FileGetNameEmptyOrTrailingSlash)
{
    EXPECT_EQ(fileGetName(""), "");
    EXPECT_EQ(fileGetName("/path/"), "");
}

TEST_F(FileUtilityTest, FileGetNameNoSlash)
{
    EXPECT_EQ(fileGetName("filename.txt"), "filename.txt");
}

TEST_F(FileUtilityTest, UnLockFileWithInvalidFd)
{
    unLockFile(-1);
    unLockFile(0);
    SUCCEED();
}

TEST_F(FileUtilityTest, CreatePathWithExistingDir)
{
    EXPECT_TRUE(createPath("/tmp/fileUtility_test/newsubdir/file"));
    rmdir("/tmp/fileUtility_test/newsubdir");
}

TEST_F(FileUtilityTest, CreatePathFailsOnInvalidPath)
{
    EXPECT_FALSE(createPath("/proc/0/invalid/deep/path/file"));
}

}  // namespace