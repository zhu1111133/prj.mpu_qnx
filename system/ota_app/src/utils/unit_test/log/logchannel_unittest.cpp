#include "gtest/gtest.h"
#include "logchannel.hpp"
#include "logcontext.hpp"
#include "logger.hpp"
#include <sstream>

using namespace bosch::bsw::swupdate::log;

class TestableLogChannel : public LogChannel
{
public:
    TestableLogChannel(const std::string& name, LogLevel level)
        : LogChannel(name, level)
    {
    }

    void write(const std::shared_ptr<LogContext>& ctx) override
    {
        m_lastWrittenCtx = ctx;
        m_writeCount++;
    }

    void testFormat(const Logger& logger, std::ostream& ost, const std::shared_ptr<LogContext>& ctx, bool enableColor, bool enableDetail)
    {
        format(logger, ost, ctx, enableColor, enableDetail);
    }

    std::shared_ptr<LogContext> getLastWrittenCtx() const
    {
        return m_lastWrittenCtx;
    }

    int getWriteCount() const
    {
        return m_writeCount;
    }

    LogLevel getLogLevelPublic() const
    {
        return m_logLevel;
    }

private:
    std::shared_ptr<LogContext> m_lastWrittenCtx;
    int m_writeCount = 0;
};

TEST(LogChannelTest, ConstructorSetsNameAndLevel)
{
    TestableLogChannel channel("test_channel", LogLevel::LWarn);
    EXPECT_EQ(channel.getChannelName(), "test_channel");
    EXPECT_EQ(channel.getLogLevelPublic(), LogLevel::LWarn);
}

TEST(LogChannelTest, SetLogLevelChangesLevel)
{
    TestableLogChannel channel("ch", LogLevel::LTrace);
    EXPECT_EQ(channel.getLogLevelPublic(), LogLevel::LTrace);

    channel.setLogLevel(LogLevel::LError);
    EXPECT_EQ(channel.getLogLevelPublic(), LogLevel::LError);
}

TEST(LogChannelTest, GetChannelNameReturnsCorrectName)
{
    TestableLogChannel channel("my_channel", LogLevel::LInfo);
    EXPECT_EQ(channel.getChannelName(), "my_channel");
}

TEST(LogChannelTest, FormatOutputsToStream)
{
    auto logger = Logger::get();
    TestableLogChannel channel("ch", LogLevel::LTrace);
    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", 42, "TestModule");
    *ctx << "test message";

    std::ostringstream oss;
    channel.testFormat(*logger, oss, ctx, false, false);

    std::string output = oss.str();
    EXPECT_FALSE(output.empty());
    EXPECT_NE(output.find("test message"), std::string::npos);
}

TEST(LogChannelTest, FormatWithDetailIncludesFileAndLine)
{
    auto logger = Logger::get();
    TestableLogChannel channel("ch", LogLevel::LTrace);
    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "myfile.cpp", "myFunction", 123, "MyModule");
    *ctx << "detailed message";

    std::ostringstream oss;
    channel.testFormat(*logger, oss, ctx, false, true);

    std::string output = oss.str();
    EXPECT_NE(output.find("myfile.cpp"), std::string::npos);
    EXPECT_NE(output.find("123"), std::string::npos);
    EXPECT_NE(output.find("myFunction"), std::string::npos);
}

TEST(LogChannelTest, FormatSkipsEmptyContextWithoutDetail)
{
    auto logger = Logger::get();
    TestableLogChannel channel("ch", LogLevel::LTrace);
    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", 1, "M");

    std::ostringstream oss;
    channel.testFormat(*logger, oss, ctx, false, false);

    std::string output = oss.str();
    EXPECT_TRUE(output.empty());
}

TEST(LogChannelTest, FormatOutputsWithDetailEvenIfEmpty)
{
    auto logger = Logger::get();
    TestableLogChannel channel("ch", LogLevel::LTrace);
    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", 1, "M");

    std::ostringstream oss;
    channel.testFormat(*logger, oss, ctx, false, true);

    std::string output = oss.str();
    EXPECT_FALSE(output.empty());
}
