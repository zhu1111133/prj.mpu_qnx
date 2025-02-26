// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#include <ara/log/logger.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace ara
{
    namespace log
    {

        Logger::Logger(const ara::core::StringView & /*ctxId*/,
                       const ara::core::StringView & /*ctxDescription*/,
                       LogLevel /*ctxDefLogLevel*/)
        {
            return;
        }

        Logger::Logger(bosch::vrte::log::ILogChannel * /*log_channel*/)
        {
            return;
        }

        LogStream Logger::LogFatal() noexcept
        {
            std::cout << "LogFatal: " << std::endl;
            ara::log::Logger log(nullptr);
            return ara::log::LogStream(LogLevel::kFatal, log);
        }

        LogStream Logger::LogError() noexcept
        {
            std::cout << "LogError: " << std::endl;
            ara::log::Logger log(nullptr);
            return ara::log::LogStream(LogLevel::kError, log);
        }

        LogStream Logger::LogWarn() noexcept
        {
            std::cout << "LogWarn: " << std::endl;
            ara::log::Logger log(nullptr);
            return ara::log::LogStream(LogLevel::kWarn, log);
        }

        LogStream Logger::LogInfo() noexcept
        {
            std::cout << "LogInfo: " << std::endl;
            ara::log::Logger log(nullptr);
            return ara::log::LogStream(LogLevel::kInfo, log);
        }

        LogStream Logger::LogDebug() noexcept
        {
            std::cout << "LogDebug: " << std::endl;
            ara::log::Logger log(nullptr);
            return ara::log::LogStream(LogLevel::kDebug, log);
        }

        LogStream Logger::LogVerbose() noexcept
        {
            std::cout << "LogVerbose: " << std::endl;
            ara::log::Logger log(nullptr);
            return ara::log::LogStream(LogLevel::kVerbose, log);
        }

        bool Logger::IsEnabled(LogLevel logLevel) const noexcept
        {
            (void)logLevel;
            return true;
        }

        void *Logger::GetContext()
        {
            return nullptr;
        }

        std::string Logger::GetId() const noexcept
        {
            std::string f_id = {"123"};
            return f_id;
        }

        Logger &CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription) noexcept
        {
            return CreateLogger(ctxId, ctxDescription, LogLevel::kError);
        }

        Logger &CreateLogger(ara::core::StringView /*ctxId*/,
                             ara::core::StringView /*ctxDescription*/,
                             LogLevel /*ctxDefLogLevel*/) noexcept
        {
            static Logger log(nullptr);
            return log;
        }


} // namespace log
} // namespace ara

void* bosch::vrte::log::ILogger::operator new(size_t size, const std::nothrow_t&) {
        }

void bosch::vrte::log::ILogger::operator delete(void* p) {
}