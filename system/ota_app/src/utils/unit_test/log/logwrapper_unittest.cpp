#include "gtest/gtest.h"
#include "logwrapper.hpp"
#include "consolechannel.hpp"

using namespace bosch::bsw::swupdate::log;
using bosch::bsw::swupdate::utl::SourceLocation;

class LogWrapperTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_logger = Logger::get();
    }

    std::shared_ptr<Logger> m_logger;
};

TEST_F(LogWrapperTest, PrintLogDoesNotCrash)
{
    LogWrapper::printLog(*m_logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "TestModule", "simple message");
}

TEST_F(LogWrapperTest, PrintLogAcceptsSourceLocation)
{
    const SourceLocation location{"logwrapper.cpp", "PrintLogAcceptsSourceLocation", 8U};
    LogWrapper::printLog(*m_logger, LogLevel::LInfo, location, "TestModule", "simple message");
}

TEST_F(LogWrapperTest, PrintLogWithFormatPlaceholders)
{
    LogWrapper::printLog(*m_logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "TestModule", "value: %", 42);
}

TEST_F(LogWrapperTest, PrintLogWithMultiplePlaceholders)
{
    LogWrapper::printLog(*m_logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "TestModule", "int: %, str: %, float: %", 123, "hello", 3.14);
}

TEST_F(LogWrapperTest, PrintLogWithDifferentLogLevels)
{
    LogWrapper::printLog(*m_logger, LogLevel::LTrace, "test.cpp", "testFn", 1, "M", "trace msg");
    LogWrapper::printLog(*m_logger, LogLevel::LDebug, "test.cpp", "testFn", 2, "M", "debug msg");
    LogWrapper::printLog(*m_logger, LogLevel::LInfo, "test.cpp", "testFn", 3, "M", "info msg");
    LogWrapper::printLog(*m_logger, LogLevel::LWarn, "test.cpp", "testFn", 4, "M", "warn msg");
    LogWrapper::printLog(*m_logger, LogLevel::LError, "test.cpp", "testFn", 5, "M", "error msg");
}

TEST_F(LogWrapperTest, PrintLogWithEmptyFormat)
{
    LogWrapper::printLog(*m_logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "M", "");
}

TEST_F(LogWrapperTest, PrintLogWithNoPlaceholders)
{
    LogWrapper::printLog(*m_logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "M", "no placeholders here");
}

TEST_F(LogWrapperTest, PrintLogWithConsecutivePlaceholders)
{
    LogWrapper::printLog(*m_logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "M", "%%", 1, 2);
}

TEST_F(LogWrapperTest, AppendLogWithSingleArg)
{
    LogContextCapturer capturer(*m_logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "M");
    LogWrapper::appendLog(capturer, "value: %", 42);
}

TEST_F(LogWrapperTest, AppendLogWithNoArgs)
{
    LogContextCapturer capturer(*m_logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "M");
    LogWrapper::appendLog(capturer, "plain text");
}

TEST_F(LogWrapperTest, AppendLogWithStringArg)
{
    LogContextCapturer capturer(*m_logger, LogLevel::LInfo, "test.cpp", "testFn", 1, "M");
    std::string str = "test_string";
    LogWrapper::appendLog(capturer, "string: %", str);
}
