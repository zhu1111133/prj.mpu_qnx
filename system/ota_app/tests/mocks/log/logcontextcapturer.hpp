#pragma once
#include "mock_core_base.hpp"
#include <memory>
#include <sstream>

namespace bosch { namespace bsw { namespace swupdate { namespace log {

enum class LogLevel { LTrace, LDebug, LInfo, LWarn, LError };

class ConsoleChannel {
public:
    using Ptr = std::shared_ptr<ConsoleChannel>;
    ConsoleChannel(const String&, LogLevel) {}
};

class Logger {
public:
    using Ptr = std::shared_ptr<Logger>;
    static Ptr get() { static Ptr inst{new Logger()}; return inst; }
    void add(ConsoleChannel::Ptr) {}
    void submit(LogLevel, const std::string&) {}
};

class LogContextCapturer {
public:
    LogContextCapturer(Logger& lg, LogLevel lv, const char*, const char*, UInt32, const char*)
        : logger_(lg), level_(lv) {}
    template<typename T> LogContextCapturer& operator<<(T&& v){ ss_<<v; return *this; }
    LogContextCapturer& operator<<(std::ostream& (*manip)(std::ostream&)){ manip(ss_); flush(); return *this; }
    ~LogContextCapturer(){ flush(); }
private:
    void flush(){ if(!flushed_){ logger_.submit(level_, ss_.str()); flushed_ = true; } }
    Logger& logger_;
    LogLevel level_;
    std::ostringstream ss_;
    bool flushed_{false};
};

inline const char* logComponentName(){ return "FM_UT"; }

#define WriteL(lv) bosch::bsw::swupdate::log::LogContextCapturer(*bosch::bsw::swupdate::log::Logger::get(), lv, __FILE__, __FUNCTION__, (UInt32)__LINE__, bosch::bsw::swupdate::log::logComponentName())
#define Log_Trace WriteL(bosch::bsw::swupdate::log::LogLevel::LTrace)
#define Log_Debug WriteL(bosch::bsw::swupdate::log::LogLevel::LDebug)
#define Log_Info  WriteL(bosch::bsw::swupdate::log::LogLevel::LInfo)
#define Log_Warn  WriteL(bosch::bsw::swupdate::log::LogLevel::LWarn)
#define Log_Error WriteL(bosch::bsw::swupdate::log::LogLevel::LError)

}}}} // namespaces