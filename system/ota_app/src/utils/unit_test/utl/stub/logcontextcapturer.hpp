#pragma once

#include <ostream>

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

#define WriteL(level) bosch::bsw::swupdate::log::LogContextCapturer( \
    *bosch::bsw::swupdate::log::Logger::get(), level, \
    __builtin_FILE(), __builtin_FUNCTION(), \
    static_cast<unsigned int>(__builtin_LINE()), logComponentName())
#define TraceL WriteL(bosch::bsw::swupdate::log::LogLevel::LTrace)
#define DebugL WriteL(bosch::bsw::swupdate::log::LogLevel::LDebug)
#define InfoL  WriteL(bosch::bsw::swupdate::log::LogLevel::LInfo)
#define WarnL  WriteL(bosch::bsw::swupdate::log::LogLevel::LWarn)
#define ErrorL WriteL(bosch::bsw::swupdate::log::LogLevel::LError)
