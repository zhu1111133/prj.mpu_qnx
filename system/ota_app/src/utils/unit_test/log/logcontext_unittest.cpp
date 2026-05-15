#include "gtest/gtest.h"
#include "logcontext.hpp"

using namespace bosch::bsw::swupdate::log;
using bosch::bsw::swupdate::utl::SourceLocation;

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

TEST(LogContextTest, ConstructorAcceptsSourceLocation)
{
    const SourceLocation location{"loc.cpp", "locFunc", 7U};
    LogContext ctx(LogLevel::LWarn, location, "TestModule");

    EXPECT_EQ(ctx.getLogLevel(), LogLevel::LWarn);
    EXPECT_EQ(ctx.getLine(), 7U);
    EXPECT_EQ(ctx.getFile(), "loc.cpp");
    EXPECT_EQ(ctx.getFunction(), "locFunc");
}
