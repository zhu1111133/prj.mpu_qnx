// generic_log
#include "logger/include/logger.hpp"

#include "log/Log.hpp"

#include "log_context/include/logcontextcapturer.hpp"

#include "log_channels/aralog_channel/include/aralogchannel.hpp"
#include "log_channels/console_channel/include/consolechannel.hpp"
#include "log_channels/slog2_channel/include/slog2channel.hpp"
#include "log_channels/file_channel/include/filechannel.hpp"

#define SWITCH_BEGIN(level) switch (level) {
#define SWITCH_END() }
#define SEVERITY_CASE(type) case Severity::type : return "["#type"]" /*PRQA S 1030 ++ #RB_DEVIATION_PJ-W3_qacpp_1030*/
#define DEFAULT() default: return ""

namespace prd
{
namespace log
{

Logger::Logger()
    : logger_{new generic::log::Logger()}
{
#ifdef LOG_ARALOG_ENABLED
    generic::log::AralogChannel::Ptr ara_log = std::make_shared<generic::log::AralogChannel>("PRD", "app_monitor", generic::log::LogLevel::LInfo);
    if (logger_ != nullptr) {
        logger_->add(ara_log);
    }
#endif

#ifdef LOG_CONSOLE_ENABLED
    generic::log::ConsoleChannel::Ptr console = std::make_shared<generic::log::ConsoleChannel>(String("ConsoleChannel"), generic::log::LogLevel::LInfo);
    if (logger_ != nullptr) {   
        logger_->add(console);
    }
#endif

#ifdef LOG_FILE_ENABLED
    generic::log::FileChannel::Ptr file = std::make_shared<generic::log::FileChannel>(String("FileChannel"), String("/log/BSW/prd.log"), generic::log::LogLevel::LInfo);
    if (logger_ != nullptr) {    
        logger_->add(file);
    }
#endif

#ifdef LOG_SLOG2_ENABLED
    String name{"rb_exmd"};
    generic::log::Slog2Channel::Ptr slog2 = std::make_shared<generic::log::Slog2Channel>(name, generic::log::LogLevel::LInfo);

    if (logger_ != nullptr) {
        logger_->add(slog2);
    }
#endif
}

Logger::~Logger()
{
    delete logger_;
}

void Logger::Log(const Severity severity, const std::string &message)
{
    switch (severity)
    {
        case Severity::DEBUG:
        {
            Log_Debug(logger_) << message;
        }
        break;

        case Severity::INFO:
        {
            Log_Info(logger_) << message;
        }
        break;

        case Severity::WARN:
        {
            Log_Warn(logger_) << message;
        }
        break;

        case Severity::ERROR:
        default:
        {
            Log_Error(logger_) << message;
        }
        break;
    }
}

Attributes attributes;
void Logger::set_logger(log::IGetProcessName &accessor)
{
    attributes.logger = this;
    attributes.accessor = &accessor; /*PRQA S 2516 ++ #RB_DEVIATION_PJ-W3_qacpp_2516*/
}

void Logger::set_loglevel(const Severity severity)
{
    attributes.LogSeverityLevel = severity;
    if (logger_ != nullptr) {
        logger_->setLevel(generic::log::LogLevel::LDebug);
    }
}
   
const char* covert2String(Severity severity)
{
    SWITCH_BEGIN(severity)
        SEVERITY_CASE(DEBUG);
        SEVERITY_CASE(INFO);
        SEVERITY_CASE(WARN);
        SEVERITY_CASE(ERROR);
        DEFAULT();
    SWITCH_END()
}

} // namespace log
} // namespace prd
