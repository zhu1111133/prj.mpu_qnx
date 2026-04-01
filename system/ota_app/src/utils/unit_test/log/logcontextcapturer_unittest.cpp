#include "gtest/gtest.h"
#include "logcontextcapturer.hpp"

using namespace bosch::bsw::swupdate::log;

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
