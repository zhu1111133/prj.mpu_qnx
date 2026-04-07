#include "gtest/gtest.h"
#include "aralogchannel.hpp"
#include "ara/log/logger.h"

using namespace bosch::bsw::swupdate::log;

class AralogChannelTest : public ::testing::Test {
protected:
    void SetUp() override { ara::log::StubControl::reset(); }
    void TearDown() override { ara::log::StubControl::reset(); }
};

TEST_F(AralogChannelTest, ConstructorWithDefaultParameters)
{
    AralogChannel channel;
    SUCCEED();
}

TEST_F(AralogChannelTest, WriteFiltersLowPriorityMessages)
{
    AralogChannel channel("TEST", "TestCh", LogLevel::LError, 180);

    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "file.cpp", "func", 1, "UT");
    *ctx << "should be filtered";
    channel.write(ctx);

    EXPECT_EQ(ara::log::StubControl::logCallCount, 0);
}

TEST_F(AralogChannelTest, WriteShortMessage)
{
    AralogChannel channel("TEST", "TestCh", LogLevel::LTrace, 180);

    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "file.cpp", "func", 1, "UT");
    *ctx << "short message";
    channel.write(ctx);

    EXPECT_EQ(ara::log::StubControl::logCallCount, 1);
}

TEST_F(AralogChannelTest, WriteSplitsLongMessage)
{
    constexpr int maxLine = 50;
    AralogChannel channel("TEST", "TestCh", LogLevel::LTrace, maxLine);

    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "file.cpp", "func", 1, "UT");
    const std::string longMsg(120, 'A');
    *ctx << longMsg;

    channel.write(ctx);

    EXPECT_GT(ara::log::StubControl::logCallCount, 1);
}

TEST_F(AralogChannelTest, WriteWithLogLevelInfo)
{
    AralogChannel channel("TEST", "TestCh", LogLevel::LTrace, 180);
    channel.write("Module", LogLevel::LInfo, "Info message");
    EXPECT_EQ(ara::log::StubControl::logCallCount, 1);
}

TEST_F(AralogChannelTest, WriteWithLogLevelError)
{
    AralogChannel channel("TEST", "TestCh", LogLevel::LTrace, 180);
    channel.write("Module", LogLevel::LError, "Error message");
    EXPECT_EQ(ara::log::StubControl::logCallCount, 1);
}

TEST_F(AralogChannelTest, WriteWithLogLevelWarn)
{
    AralogChannel channel("TEST", "TestCh", LogLevel::LTrace, 180);
    channel.write("Module", LogLevel::LWarn, "Warn message");
    EXPECT_EQ(ara::log::StubControl::logCallCount, 1);
}

TEST_F(AralogChannelTest, WriteWithLogLevelDebug)
{
    AralogChannel channel("TEST", "TestCh", LogLevel::LTrace, 180);
    channel.write("Module", LogLevel::LDebug, "Debug message");
    EXPECT_EQ(ara::log::StubControl::logCallCount, 1);
}

TEST_F(AralogChannelTest, WriteWithLogLevelTrace)
{
    AralogChannel channel("TEST", "TestCh", LogLevel::LTrace, 180);
    channel.write("Module", LogLevel::LTrace, "Trace message");
    EXPECT_EQ(ara::log::StubControl::logCallCount, 1);
}

TEST_F(AralogChannelTest, WriteWithUnknownLogLevel)
{
    AralogChannel channel("TEST", "TestCh", LogLevel::LTrace, 180);
    channel.write("Module", static_cast<LogLevel>(99), "Unknown level message");
    EXPECT_EQ(ara::log::StubControl::logCallCount, 0);
}
