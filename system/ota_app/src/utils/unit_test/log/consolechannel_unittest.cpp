#include "gtest/gtest.h"
#include "consolechannel.hpp"
#include "logcontext.hpp"

using namespace bosch::bsw::swupdate::log;

TEST(ConsoleChannelTest, FiltersMessagesBelowLevel)
{
    ConsoleChannel channel("test", LogLevel::LError);
    auto ctx = std::make_shared<LogContext>(LogLevel::LTrace, "f.cpp", "fn", 1, "M");
    *ctx << "should not appear";
    channel.write(ctx);
}

TEST(ConsoleChannelTest, WritesMessageAtOrAboveLevel)
{
    ConsoleChannel channel("test", LogLevel::LError);
    auto ctx = std::make_shared<LogContext>(LogLevel::LError, "f.cpp", "fn", 1, "M");
    *ctx << "error message";
    channel.write(ctx);
}
