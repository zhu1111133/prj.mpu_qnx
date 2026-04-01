#include "gtest/gtest.h"
#include "aralogchannel.hpp"
#include "ara/log/logger.h"

using namespace bosch::bsw::swupdate::log;

class AralogChannelTest : public ::testing::Test {
protected:
    void SetUp() override { ara::log::StubControl::reset(); }
    void TearDown() override { ara::log::StubControl::reset(); }
};

TEST_F(AralogChannelTest, WriteFiltersLowPriorityMessages)
{
    AralogChannel channel("TEST", "TestCh", LogLevel::LError, 180);

    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "file.cpp", "func", 1, "UT");
    *ctx << "should be filtered";
    channel.write(ctx);

    EXPECT_EQ(ara::log::StubControl::logCallCount, 0);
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
