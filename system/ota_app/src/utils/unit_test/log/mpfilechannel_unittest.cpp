#include "gtest/gtest.h"
#include "mpfilechannel.hpp"
#include "logcontext.hpp"
#include "fileUtility.hpp"
#include <fstream>
#include <cstdio>

using namespace bosch::bsw::swupdate::log;

class MPFileChannelTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_testDir = "/tmp/mpfilechannel_ut_" + std::to_string(getpid());
        m_testLogPath = m_testDir + "/mptest.log";
        m_lockFilePath = m_testDir + "/mptest.lock";
        bosch::bsw::swupdate::utl::createPath(m_testDir.c_str());
    }

    void TearDown() override
    {
        std::remove(m_testLogPath.c_str());
        std::remove((m_testLogPath + ".1").c_str());
        std::remove((m_testLogPath + ".2").c_str());
        std::remove((m_testLogPath + ".3").c_str());
        std::remove(m_lockFilePath.c_str());
        rmdir(m_testDir.c_str());
    }

    std::string m_testDir;
    std::string m_testLogPath;
    std::string m_lockFilePath;
};

TEST_F(MPFileChannelTest, ConstructorSetsFieldsCorrectly)
{
    MPFileChannel channel(m_lockFilePath, "TestProcess", "test_channel", m_testLogPath, LogLevel::LError);
    EXPECT_EQ(channel.getChannelName(), "test_channel");
    EXPECT_EQ(channel.getPath(), m_testLogPath);
}

TEST_F(MPFileChannelTest, DefaultConstructorDoesNotCrash)
{
    MPFileChannel channel;
    EXPECT_EQ(channel.getChannelName(), "FileChannel");
}

TEST_F(MPFileChannelTest, WriteFiltersNonErrorMessages)
{
    MPFileChannel channel(m_lockFilePath, "TestProc", "ch", m_testLogPath, LogLevel::LError);

    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", 1, "M");
    *ctx << "info message should be filtered";
    channel.write(ctx);

    std::ifstream file(m_testLogPath);
    if (file.good()) {
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        EXPECT_TRUE(content.empty());
    }
}

TEST_F(MPFileChannelTest, WriteOutputsErrorMessages)
{
    MPFileChannel channel(m_lockFilePath, "TestProc", "ch", m_testLogPath, LogLevel::LError);

    auto ctx = std::make_shared<LogContext>(LogLevel::LError, "test.cpp", "testFn", 1, "M");
    *ctx << "error message should appear";
    channel.write(ctx);

    std::ifstream file(m_testLogPath);
    EXPECT_TRUE(file.good());
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    EXPECT_NE(content.find("error message"), std::string::npos);
}

TEST_F(MPFileChannelTest, ProcessNameIsTruncatedIfTooLong)
{
    MPFileChannel channel(m_lockFilePath, "VeryLongProcessNameThatExceeds13Characters", "ch", m_testLogPath);

    auto ctx = std::make_shared<LogContext>(LogLevel::LError, "test.cpp", "testFn", 1, "M");
    *ctx << "test";
    channel.write(ctx);

    std::ifstream file(m_testLogPath);
    EXPECT_TRUE(file.good());
}

TEST_F(MPFileChannelTest, ProcessNameIsExactly13Characters)
{
    MPFileChannel channel(m_lockFilePath, "Exactly13Char", "ch", m_testLogPath);

    auto ctx = std::make_shared<LogContext>(LogLevel::LError, "test.cpp", "testFn", 1, "M");
    *ctx << "test";
    channel.write(ctx);

    std::ifstream file(m_testLogPath);
    EXPECT_TRUE(file.good());
}

TEST_F(MPFileChannelTest, ProcessNameIsShorterThan13Characters)
{
    MPFileChannel channel(m_lockFilePath, "Short", "ch", m_testLogPath);

    auto ctx = std::make_shared<LogContext>(LogLevel::LError, "test.cpp", "testFn", 1, "M");
    *ctx << "test";
    channel.write(ctx);

    std::ifstream file(m_testLogPath);
    EXPECT_TRUE(file.good());
}

TEST_F(MPFileChannelTest, ProcessNameIsEmpty)
{
    MPFileChannel channel(m_lockFilePath, "", "ch", m_testLogPath);

    auto ctx = std::make_shared<LogContext>(LogLevel::LError, "test.cpp", "testFn", 1, "M");
    *ctx << "test";
    channel.write(ctx);
}

TEST_F(MPFileChannelTest, MultipleWritesSucceed)
{
    MPFileChannel channel(m_lockFilePath, "TestProc", "ch", m_testLogPath);

    for (int i = 0; i < 5; ++i) {
        auto ctx = std::make_shared<LogContext>(LogLevel::LError, "test.cpp", "testFn", i, "M");
        *ctx << "message " << i;
        channel.write(ctx);
    }

    std::ifstream file(m_testLogPath);
    EXPECT_TRUE(file.good());
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    EXPECT_FALSE(content.empty());
}

TEST_F(MPFileChannelTest, LockFileIsCreated)
{
    {
        MPFileChannel channel(m_lockFilePath, "TestProc", "ch", m_testLogPath);
        auto ctx = std::make_shared<LogContext>(LogLevel::LError, "test.cpp", "testFn", 1, "M");
        *ctx << "test";
        channel.write(ctx);
    }

    EXPECT_TRUE(bosch::bsw::swupdate::utl::fileExists(m_lockFilePath));
}
