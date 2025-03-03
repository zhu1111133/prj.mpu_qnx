#include <iomanip>
#include "logcontext.hpp"
#include "threadhelper.hpp"

namespace generic
{
namespace log
{

LogContext::LogContext(const LogLevel level, const Char *file, const Char *function, UInt32 line, const Char *module)
    : std::ostringstream() /*PRQA S 4052 ++ #RB_DEVIATION_PJ-W3_qacpp_4052*/
    , level_{level}
    , file_{file}
    , function_{function}
    , line_{line}
    , module_{module}
    , thread_name_{utl::ThreadHelper::getThreadName()}
{
    // std::ostringstream oss;

    const UInt64 len = module_.length();
    const UInt64 maxLength = 13;

    if (len > maxLength) {
        module_ = module_.substr(0, maxLength);
        module_ = "[" + module_ + "]";
    }
    else if (len == maxLength) {
        module_ = "[" + module_ + "]";
    }
    else if (len < maxLength && len > 0) {
        const UInt64 spacenum = maxLength - len;
        module_ = "[" + module_ + "]";
        const auto ignored = module_.insert(module_.begin(), spacenum, ' ');
        static_cast<void>(ignored);
    }
    else {
    }
}

LogLevel LogContext::getLogLevel() const
{
    return level_;
}

UInt32 LogContext::getLine() const
{
    return line_;
}

const String& LogContext::getFile() const
{
    return file_;
}

const String& LogContext::getFunction() const
{
    return function_;
}

const String& LogContext::getModule() const
{
    return module_;
}

const String& LogContext::getThreadName() const
{
    return thread_name_;
}

}  // namespace log
}  // namespace generic

