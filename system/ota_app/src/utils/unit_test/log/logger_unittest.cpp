#include "gtest/gtest.h"
#include "logger.hpp"
#include "consolechannel.hpp"

using namespace bosch::bsw::swupdate::log;

TEST(LoggerTest, GetReturnsSameSingleton)
{
    auto logger1 = Logger::get();
    auto logger2 = Logger::get();
    EXPECT_EQ(logger1.get(), logger2.get());
    EXPECT_NE(logger1, nullptr);
}

TEST(LoggerTest, AddAndDeleteChannel)
{
    auto logger = std::make_shared<Logger>();
    auto channel = std::make_shared<ConsoleChannel>("test_ch");
    logger->add(channel);
    logger->del("test_ch");
    logger->del("non_existent");
}
