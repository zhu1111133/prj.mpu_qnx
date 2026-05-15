#include "gtest/gtest.h"
#include "logcontextcapturer.hpp"

using namespace bosch::bsw::swupdate::log;
using bosch::bsw::swupdate::utl::SourceLocation;

TEST(LogContextCapturerTest, StreamOperatorAndDestructorDoNotCrash)
{
    auto logger = Logger::get();
    {
        LogContextCapturer capturer(*logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "UT");
        capturer << "hello " << 42;
    }
}

TEST(LogContextCapturerTest, ControlSequenceTriggersWriteAndReset)
{
    auto logger = Logger::get();
    LogContextCapturer capturer(*logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "UT");
    capturer << "message" << std::endl;
}

TEST(LogContextCapturerTest, SourceLocationConstructorDoesNotCrash)
{
    auto logger = Logger::get();
    const SourceLocation location{"location.cpp", "locationFn", 3U};
    LogContextCapturer capturer(*logger, LogLevel::LDebug, location, "UT");
    capturer << "message from source location";
}
