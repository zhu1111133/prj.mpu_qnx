#pragma once
#ifndef SWUPDATE_LOGGER_HPP
#define SWUPDATE_LOGGER_HPP
#endif

#include <ostream>
#include "threadhelper.hpp"

inline const char* logComponentName() { return "UT"; }

namespace bosch {
namespace bsw {
namespace swupdate {
namespace log {

enum class LogLevel : unsigned char { LTrace, LDebug, LInfo, LWarn, LError };

class Logger {
public:
    static Logger* get()
    {
        static Logger inst;
        return &inst;
    }
};

class LogContextCapturer {
public:
    LogContextCapturer() = default;
    LogContextCapturer(Logger&, LogLevel, const char*, const char*, unsigned int, const char*) {}

    template <typename T>
    LogContextCapturer& operator<<(T&&) { return *this; }

    LogContextCapturer& operator<<(std::ostream& (*)(std::ostream&)) noexcept { return *this; }
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#define WriteLevel(logger, level) bosch::bsw::swupdate::log::LogContextCapturer( \
    *logger, level, \
    __builtin_FILE(), __builtin_FUNCTION(), \
    static_cast<unsigned int>(__builtin_LINE()), logComponentName())
#define Log_Trace(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LTrace)
#define Log_Debug(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LDebug)
#define Log_Info(logger)  WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LInfo)
#define Log_Warn(logger)  WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LWarn)
#define Log_Error(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LError)
#define WriteL(level) WriteLevel(bosch::bsw::swupdate::log::Logger::get(), level)
#define TraceL WriteL(bosch::bsw::swupdate::log::LogLevel::LTrace)
#define DebugL WriteL(bosch::bsw::swupdate::log::LogLevel::LDebug)
#define InfoL  WriteL(bosch::bsw::swupdate::log::LogLevel::LInfo)
#define WarnL  WriteL(bosch::bsw::swupdate::log::LogLevel::LWarn)
#define ErrorL WriteL(bosch::bsw::swupdate::log::LogLevel::LError)
