#pragma once
#include <memory>
#include <sstream>
#include <utility>

namespace bosch { namespace bsw {
using Char = char;
using UInt32 = unsigned int;
}}

namespace bosch { namespace bsw { namespace swupdate { namespace log {

enum class LogLevel { LTrace, LDebug, LInfo, LWarn, LError };

class Logger {
public:
    static Logger* get() {
        static Logger inst;
        return &inst;
    }
    void submit(LogLevel, const std::string&) {}
};

class LogContextCapturer {
public:
    using Ptr = std::shared_ptr<LogContextCapturer>;

    LogContextCapturer() noexcept
        : m_logger(*Logger::get()), m_level(LogLevel::LInfo) {}

    LogContextCapturer(Logger& logger,
                       LogLevel level,
                       const Char*,
                       const Char*,
                       UInt32,
                       const Char*)
        : m_logger(logger), m_level(level) {}

    template<typename T>
    LogContextCapturer& operator<<(T&& d) {
        m_ss << std::forward<T>(d);
        return *this;
    }

    LogContextCapturer& operator<<(std::ostream& (*manip)(std::ostream&)) {
        manip(m_ss);
        flush();
        return *this;
    }

    ~LogContextCapturer() { flush(); }

private:
    void flush() {
        if (!flushed_) {
            m_logger.submit(m_level, m_ss.str());
            flushed_ = true;
        }
    }

    Logger&      m_logger;
    LogLevel     m_level;
    std::stringstream m_ss;
    bool         flushed_{false};
};

// Provide a single weak component name symbol for tests
inline const bosch::bsw::Char* logComponentName() { return "UT"; }

#define WriteL(level) bosch::bsw::swupdate::log::LogContextCapturer(*bosch::bsw::swupdate::log::Logger::get(), level, __FILE__, __FUNCTION__, static_cast<bosch::bsw::UInt32>(__LINE__), logComponentName())
#define TraceL WriteL(bosch::bsw::swupdate::log::LogLevel::LTrace)
#define DebugL WriteL(bosch::bsw::swupdate::log::LogLevel::LDebug)
#define InfoL  WriteL(bosch::bsw::swupdate::log::LogLevel::LInfo)
#define WarnL  WriteL(bosch::bsw::swupdate::log::LogLevel::LWarn)
#define ErrorL WriteL(bosch::bsw::swupdate::log::LogLevel::LError)

#define WriteLevel(logger, level) bosch::bsw::swupdate::log::LogContextCapturer(*logger, level, __FILE__, __FUNCTION__, static_cast<bosch::bsw::UInt32>(__LINE__), logComponentName())
#define Log_Trace(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LTrace)
#define Log_Debug(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LDebug)
#define Log_Info(logger)  WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LInfo)
#define Log_Warn(logger)  WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LWarn)
#define Log_Error(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LError)

}}}} // namespaces