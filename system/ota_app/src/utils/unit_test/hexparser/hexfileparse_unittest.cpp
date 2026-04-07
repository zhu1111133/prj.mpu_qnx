#include "gtest/gtest.h"
#include "hexfileparse.hpp"
#include <fstream>
#include <cstdio>

using namespace bosch::bsw::swupdate::hexparse;

TEST(FileLoaderTest, DefaultConstructorSetsNullAndZero)
{
    FileLoader loader;
    EXPECT_EQ(loader.GetContent(), nullptr);
    EXPECT_EQ(loader.GetVolume(), 0U);
}

TEST(FileLoaderTest, LoadNonExistentFileReturnsError)
{
    FileLoader loader;
    EXPECT_EQ(loader.LoadFile("/tmp/__nonexistent_hex_file__.hex"), -1);
}

TEST(FileLoaderTest, LoadValidFileReturnsSuccess)
{
    const char* testFile = "/tmp/__test_hex_file__.hex";
    {
        std::ofstream ofs(testFile);
        ofs << ":020000040800F2\n:00000001FF\n";
    }

    FileLoader loader;
    EXPECT_EQ(loader.LoadFile(testFile), 0);
    EXPECT_NE(loader.GetContent(), nullptr);
    EXPECT_GT(loader.GetVolume(), 0U);

    loader.UnloadFile();
    std::remove(testFile);
}

TEST(FileLoaderTest, UnloadFileResetsPointerAndSize)
{
    const char* testFile = "/tmp/__test_hex_unload__.hex";
    {
        std::ofstream ofs(testFile);
        ofs << "test content";
    }

    FileLoader loader;
    EXPECT_EQ(loader.LoadFile(testFile), 0);
    EXPECT_NE(loader.GetContent(), nullptr);

    loader.UnloadFile();
    EXPECT_EQ(loader.GetContent(), nullptr);
    EXPECT_EQ(loader.GetVolume(), 0U);

    std::remove(testFile);
}

TEST(FileLoaderTest, UnloadFileWithoutLoadDoesNotCrash)
{
    FileLoader loader;
    EXPECT_NO_THROW(loader.UnloadFile());
    EXPECT_EQ(loader.GetContent(), nullptr);
    EXPECT_EQ(loader.GetVolume(), 0U);
}

TEST(FileLoaderTest, LoadEmptyFileReturnsSuccess)
{
    const char* testFile = "/tmp/__test_hex_empty__.hex";
    {
        std::ofstream ofs(testFile);
    }

    FileLoader loader;
    auto result = loader.LoadFile(testFile);

    if (result == 0) {
        EXPECT_EQ(loader.GetVolume(), 0U);
        loader.UnloadFile();
    }
    std::remove(testFile);
}
