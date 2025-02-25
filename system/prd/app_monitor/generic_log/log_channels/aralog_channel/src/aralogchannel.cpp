#include <sstream>
#include "aralogchannel.hpp"
#include "logger.hpp"
#include "ara/ara_log_includes.h"


namespace generic
{
namespace log
{
void AralogChannel::write(const std::shared_ptr<LogContext> &ctx)
{
    if (level_ > ctx->getLogLevel()) {
        return;
    }

    switch (ctx->getLogLevel()) 
    {
    case LogLevel::LInfo:
        logger_.LogInfo() << ctx->getModule() << ctx->str();
        break;
    case LogLevel::LError:
        logger_.LogError() << ctx->getModule() << ctx->str();
        break;
    case LogLevel::LWarn:
        logger_.LogWarn() << ctx->getModule() << ctx->str();
        break;
    case LogLevel::LDebug:
        logger_.LogDebug() << ctx->getModule() << ctx->str();
        break;
    case LogLevel::LTrace:
        logger_.LogVerbose() << ctx->getModule() << ctx->str();
        break;
    default:
        break;
    }
}
AralogChannel::AralogChannel(const String &ctxID, const String &name, LogLevel level)
    : LogChannel(name, level)
    , logger_{ara::log::CreateLogger(ctxID, name,ara::log::LogLevel::kVerbose)}
{
}

}  // namespace log
}  // namespace generic

