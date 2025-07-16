// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#include <ara/log/logger.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace ara
{
    namespace log
    {

        LogStream::LogStream(LogLevel /*logLevel*/, Logger & /*logger*/) noexcept
        {
            return;
        }

        LogStream::LogStream(LogLevel /*logLevel*/, bosch::vrte::log::ILogChannel * /*logger*/) noexcept
        {
            return;
        }

        LogStream::~LogStream()
        {
            return;
        }

        void LogStream::Flush() noexcept
        {
            return;
        }

        LogStream &LogStream::operator<<(bool /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(std::uint16_t /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(std::uint32_t /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::LogStream::operator<<(std::uint64_t /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(std::int8_t /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(std::int16_t /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(std::int32_t /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(std::int64_t /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(float /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(double /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(const char *const value) noexcept
        {
            std::cout << value << std::endl;
            return *this;
        }

        LogStream &LogStream::operator<<(const LogHex8 & /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(const LogHex16 & /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(const LogHex32 & /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(const LogHex64 & /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(const LogBin8 & /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(const LogBin16 & /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(const LogBin32 & /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(const LogBin64 & /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(const ara::core::StringView /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(const ara::core::String & /*value*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::WithLocation(core::StringView /*file*/, int /*line*/) noexcept
        {
            return *this;
        }

        LogStream &LogStream::operator<<(core::Span<const core::Byte> /*data*/) noexcept
        {
            return *this;
        }

        void LogStream::putValue(bool /*value*/, const char * /*name*/, const char * /*ignore*/) noexcept
        {
            return;
        }

        void LogStream::putValue(std::uint8_t /*value*/,
                                 const char * /*name*/,
                                 const char * /*unit*/) noexcept
        {
            return;
        }

        void LogStream::putValue(std::uint16_t /*value*/,
                                 const char * /*name*/,
                                 const char * /*unit*/) noexcept
        {
            return;
        }

        void LogStream::putValue(std::uint32_t /*value*/,
                                 const char * /*name*/,
                                 const char * /*unit*/) noexcept
        {
            return;
        }

        void LogStream::putValue(std::uint64_t /*value*/,
                                 const char * /*name*/,
                                 const char * /*unit*/) noexcept
        {
            return;
        }

        void LogStream::putValue(std::int8_t /*value*/, const char * /*name*/, const char * /*unit*/) noexcept
        {
            return;
        }

        void LogStream::putValue(std::int16_t /*value*/,
                                 const char * /*name*/,
                                 const char * /*unit*/) noexcept
        {
            return;
        }

        void LogStream::putValue(std::int32_t /*value*/,
                                 const char * /*name*/,
                                 const char * /*unit*/) noexcept
        {
            return;
        }

        void LogStream::putValue(std::int64_t /*value*/,
                                 const char * /*name*/,
                                 const char * /*unit*/) noexcept
        {
            return;
        }

        void LogStream::putValue(float /*value*/, const char * /*name*/, const char * /*unit*/) noexcept
        {
            return;
        }

        void LogStream::putValue(double /*value*/, const char * /*name*/, const char * /*unit*/) noexcept
        {
            return;
        }

        void LogStream::putValue(const ara::core::StringView & /*value*/,
                                 const char * /*name*/,
                                 const char * /*ignore*/) noexcept
        {
            return;
        }

        void LogStream::putValue(const char * /*value*/,
                                 const char * /*name*/,
                                 const char * /*ignore*/) noexcept
        {
            return;
        }

        void LogStream::putValue(const ara::core::Span<const ara::core::Byte> & /*value*/,
                                 const char * /*name*/,
                                 const char * /*ignore*/) noexcept
        {
            return;
        }

        LogStream &operator<<(LogStream &out, LogLevel /*value*/) noexcept
        {
            return out;
        }

    } // namespace log
} // namespace ara