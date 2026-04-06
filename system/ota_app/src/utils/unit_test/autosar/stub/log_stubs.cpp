#include "logchannel.hpp"
#include "logcontext.hpp"
#include "logger.hpp"

namespace bosch {
namespace bsw {
namespace swupdate {
namespace log {

LogChannel::LogChannel(const String& name, const LogLevel level)
    : m_channelName{name}
    , m_logLevel{level}
{
}

void LogChannel::setLogLevel(LogLevel logLevel)
{
    m_logLevel = logLevel;
}

const String& LogChannel::getChannelName() const&
{
    return m_channelName;
}

void LogChannel::format(const Logger& logger, std::ostream& ost,
                        const std::shared_ptr<LogContext>& ctx,
                        Bool enableColor, Bool enableDetail)
{
    std::ignore = logger;
    std::ignore = ost;
    std::ignore = ctx;
    std::ignore = enableColor;
    std::ignore = enableDetail;
}

LogContext::LogContext(const LogLevel level, const Char* file, const Char* function,
                      UInt32 line, const Char* module)
    : std::ostringstream{}
    , m_logLevel{level}
    , m_file{file}
    , m_function{function}
    , m_line{line}
    , m_module{module}
    , m_threadName{"UT"}
    , m_timeStamp{"00:00:00.000"}
{
}

LogLevel LogContext::getLogLevel() const { return m_logLevel; }
UInt32 LogContext::getLine() const { return m_line; }
const String& LogContext::getFile() const& { return m_file; }
const String& LogContext::getFunction() const& { return m_function; }
const String& LogContext::getModule() const& { return m_module; }
const String& LogContext::getThreadName() const& { return m_threadName; }
const String& LogContext::getTimeStamp() const& { return m_timeStamp; }

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
