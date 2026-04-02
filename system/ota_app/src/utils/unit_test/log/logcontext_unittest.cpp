#include "gtest/gtest.h"
#include "logcontext.hpp"

using namespace bosch::bsw::swupdate::log;

TEST(LogContextTest, ConstructorSetsFieldsCorrectly)
{
    LogContext ctx(LogLevel::LError, "test.cpp", "testFunc", 42, "TestModule");
    EXPECT_EQ(ctx.getLogLevel(), LogLevel::LError);
    EXPECT_EQ(ctx.getLine(), 42U);
    EXPECT_EQ(ctx.getFile(), "test.cpp");
    EXPECT_EQ(ctx.getFunction(), "testFunc");
    EXPECT_FALSE(ctx.getTimeStamp().empty());
}

TEST(LogContextTest, StreamOperatorAppendsToBuffer)
{
    LogContext ctx(LogLevel::LInfo, "f.cpp", "fn", 1, "M");
    ctx << "hello " << 123;
    EXPECT_NE(ctx.str().find("hello"), std::string::npos);
    EXPECT_NE(ctx.str().find("123"), std::string::npos);
}
