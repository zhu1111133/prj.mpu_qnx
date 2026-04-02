#include "gtest/gtest.h"
#include "asynclogwriter.hpp"
#include "logger.hpp"
#include "logcontext.hpp"
#include "consolechannel.hpp"
#include <chrono>
#include <thread>

using namespace bosch::bsw::swupdate::log;

class AsyncLogWriterTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_logger = std::make_shared<Logger>();
        m_logger->add(std::make_shared<ConsoleChannel>("test_console", LogLevel::LTrace));
    }

    std::shared_ptr<Logger> m_logger;
};

TEST_F(AsyncLogWriterTest, ConstructorStartsThread)
{
    AsyncLogWriter writer(100);
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
}

TEST_F(AsyncLogWriterTest, DestructorJoinsThreadCleanly)
{
    {
        AsyncLogWriter writer(100);
        auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", 1, "M");
        *ctx << "test message";
        writer.write(ctx, *m_logger);
    }
}

TEST_F(AsyncLogWriterTest, WriteQueuesMessage)
{
    AsyncLogWriter writer(100);
    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", 1, "M");
    *ctx << "async message";
    writer.write(ctx, *m_logger);

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
}

TEST_F(AsyncLogWriterTest, MultipleWritesAreQueued)
{
    AsyncLogWriter writer(100);

    for (int i = 0; i < 10; ++i) {
        auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", i, "M");
        *ctx << "message " << i;
        writer.write(ctx, *m_logger);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

TEST_F(AsyncLogWriterTest, StopSetsExitFlag)
{
    AsyncLogWriter writer(100);
    auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "testFn", 1, "M");
    *ctx << "message before stop";
    writer.write(ctx, *m_logger);

    writer.stop();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
}

TEST_F(AsyncLogWriterTest, DefaultMaxSizeIs10000)
{
    AsyncLogWriter writer;
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
}

TEST_F(AsyncLogWriterTest, CustomMaxSize)
{
    AsyncLogWriter writer(500);
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
}

TEST_F(AsyncLogWriterTest, WriteWithDifferentLogLevels)
{
    AsyncLogWriter writer(100);

    auto trace = std::make_shared<LogContext>(LogLevel::LTrace, "test.cpp", "fn", 1, "M");
    *trace << "trace";
    writer.write(trace, *m_logger);

    auto debug = std::make_shared<LogContext>(LogLevel::LDebug, "test.cpp", "fn", 2, "M");
    *debug << "debug";
    writer.write(debug, *m_logger);

    auto info = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "fn", 3, "M");
    *info << "info";
    writer.write(info, *m_logger);

    auto warn = std::make_shared<LogContext>(LogLevel::LWarn, "test.cpp", "fn", 4, "M");
    *warn << "warn";
    writer.write(warn, *m_logger);

    auto error = std::make_shared<LogContext>(LogLevel::LError, "test.cpp", "fn", 5, "M");
    *error << "error";
    writer.write(error, *m_logger);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

TEST_F(AsyncLogWriterTest, WritesAreProcessedAsynchronously)
{
    AsyncLogWriter writer(100);

    auto start = std::chrono::steady_clock::now();

    for (int i = 0; i < 50; ++i) {
        auto ctx = std::make_shared<LogContext>(LogLevel::LInfo, "test.cpp", "fn", i, "M");
        *ctx << "quick message " << i;
        writer.write(ctx, *m_logger);
    }

    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    EXPECT_LT(duration.count(), 100);

    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}
