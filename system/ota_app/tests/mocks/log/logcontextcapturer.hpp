#pragma once
#include "mock_core_base.hpp"
#include <memory>
#include <sstream>
#include <iostream>

namespace bosch { namespace bsw { namespace swupdate { namespace log {

enum class LogLevel { LTrace, LDebug, LInfo, LWarn, LError };

class Logger {
public:
    using Ptr = std::shared_ptr<Logger>;
    static Ptr get(){ static Ptr inst{new Logger()}; return inst; }
    void setLevel(LogLevel) {}
    void add(...) {}
    void submit(LogLevel, const std::string& msg) { std::cout << msg << std::endl; }
};

inline const char* logComponentName(){ return "FM_UT"; }

class LogContextCapturer {
public:
    LogContextCapturer(Logger& lg, LogLevel lv, const char*, const char*, UInt32, const char*)
        : logger_(lg), level_(lv) {}
    template<typename T> LogContextCapturer& operator<<(T&& v){ ss_<<v; return *this; }
    LogContextCapturer& operator<<(std::ostream& (*manip)(std::ostream&)){ manip(ss_); flush(); return *this; }
    ~LogContextCapturer(){ flush(); }
private:
    void flush(){ if(!flushed_){ logger_.submit(level_, ss_.str()); flushed_=true; } }
    Logger& logger_;
    LogLevel level_;
    std::ostringstream ss_;
    bool flushed_{false};
};

#define WriteLevel(loggerExpr, level) bosch::bsw::swupdate::log::LogContextCapturer(*(loggerExpr), level, __FILE__, __FUNCTION__, (UInt32)__LINE__, bosch::bsw::swupdate::log::logComponentName())
#define Log_Debug(lg) WriteLevel(lg, bosch::bsw::swupdate::log::LogLevel::LDebug)
#define Log_Info(lg)  WriteLevel(lg, bosch::bsw::swupdate::log::LogLevel::LInfo)
#define Log_Warn(lg)  WriteLevel(lg, bosch::bsw::swupdate::log::LogLevel::LWarn)
#define Log_Error(lg) WriteLevel(lg, bosch::bsw::swupdate::log::LogLevel::LError)
#define WarnL Log_Warn(bosch::bsw::swupdate::log::Logger::get())

}}}} // namespaces