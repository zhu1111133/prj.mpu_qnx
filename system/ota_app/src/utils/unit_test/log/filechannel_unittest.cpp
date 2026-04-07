#include "gtest/gtest.h"
#include "filechannel.hpp"
#include "logcontext.hpp"
#include "fileUtility.hpp"
#include <fstream>
#include <cstdio>

using namespace bosch::bsw::swupdate::log;

class FileChannelTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_testDir = "/tmp/filechannel_ut_" + std::to_string(getpid());
        m_testLogPath = m_testDir + "/test.log";
        bosch::bsw::swupdate::utl::createPath(m_testDir.c_str());
    }

    void TearDown() override
    {
        std::remove(m_testLogPath.c_str());
        std::remove((m_testLogPath + ".1").c_str());
        std::remove((m_testLogPath + ".2").c_str());
        std::remove((m_testLogPath + ".3").c_str());
        rmdir(m_testDir.c_str());
    }

    std::string m_testDir;
    std::string m_testLogPath;
};

TEST_F(FileChannelTest, ConstructorSetsFieldsCorrectly)
{
    FileChannel channel("test_channel", m_testLogPath, LogLevel::LInfo, true, 3, 1024);
    EXPECT_EQ(channel.getChannelName(), "test_channel");
    EXPECT_EQ(channel.getPath(), m_testLogPath);
}

TEST_F(FileChannelTest, GetPathReturnsConfiguredPath)
{
    FileChannel channel("ch", m_testLogPath);
    EXPECT_EQ(channel.getPath(), m_testLogPath);
}

TEST_F(FileChannelTest, SetPathChangesPath)
{
    FileChannel channel("ch", m_testLogPath);
    std::string newPath = m_testDir + "/new.log";
    channel.setPath(newPath);
    EXPECT_EQ(channel.getPath(), newPath);
    std::remove(newPath.c_str());
}

TEST_F(FileChannelTest, WriteCreatesLogFile)
{
    FileChannel channel("ch", m_testLogPath, LogLevel::LTrace);
    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", 1, "TestModule");
    *ctx << "test message";
    channel.write(ctx);

    std::ifstream file(m_testLogPath);
    EXPECT_TRUE(file.good());
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    EXPECT_FALSE(content.empty());
}

TEST_F(FileChannelTest, WriteFiltersMessagesBelowLevel)
{
    FileChannel channel("ch", m_testLogPath, LogLevel::LError);
    auto ctx = std::make_shared<LogContext>(LogLevel::LTrace, "test.cpp", "testFn", 1, "TestModule");
    *ctx << "should not appear";
    channel.write(ctx);

    std::ifstream file(m_testLogPath);
    if (file.good()) {
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        EXPECT_TRUE(content.empty());
    }
}

TEST_F(FileChannelTest, WriteOutputsMessageAtOrAboveLevel)
{
    FileChannel channel("ch", m_testLogPath, LogLevel::LError);
    auto ctx = std::make_shared<LogContext>(LogLevel::LError, "test.cpp", "testFn", 1, "TestModule");
    *ctx << "error message";
    channel.write(ctx);

    std::ifstream file(m_testLogPath);
    EXPECT_TRUE(file.good());
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    EXPECT_FALSE(content.empty());
}

TEST_F(FileChannelTest, DefaultValuesAreCorrect)
{
    FileChannel channel;
    EXPECT_EQ(channel.getChannelName(), "FileChannel");
    EXPECT_EQ(channel.getPath(), "FileChannel.log");
}

TEST_F(FileChannelTest, MultipleWritesAppendToFile)
{
    FileChannel channel("ch", m_testLogPath, LogLevel::LTrace);

    auto ctx1 = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", 1, "M");
    *ctx1 << "first message";
    channel.write(ctx1);

    auto ctx2 = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", 2, "M");
    *ctx2 << "second message";
    channel.write(ctx2);

    std::ifstream file(m_testLogPath);
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    EXPECT_NE(content.find("first"), std::string::npos);
    EXPECT_NE(content.find("second"), std::string::npos);
}
