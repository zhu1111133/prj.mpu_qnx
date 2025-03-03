#include <process.h>

#include "slog2channel.hpp"

// logapi lib
#include "logger/log.h" 

namespace generic
{
namespace log
{
void Slog2Channel::write(const std::shared_ptr<LogContext> &ctx)
{
    LogLevel ctx_level = ctx->getLogLevel();
    if (level_ > ctx_level) {
        return;
    }

    switch (ctx_level)
    {
        case LogLevel::LTrace:
        case LogLevel::LDebug:
        {
            // LOGD("%s", ctx->str().c_str());
            LOGI("%s", ctx->str().c_str());
        }
        break;

        case LogLevel::LInfo:
        {
            LOGI("%s", ctx->str().c_str());
        }
        break;

        case LogLevel::LWarn:
        {
            LOGW("%s", ctx->str().c_str());
        }
        break;

        case LogLevel::LError:
        default:
        {
            STDOUT_MT_LOGW("[%d]\t%s", gettid(), ctx->str().c_str());
            LOGE("%s", ctx->str().c_str());
        }
        break;
    }
}

Slog2Channel::Slog2Channel(const String &name, LogLevel level)
    : LogChannel(name, level)
{
    LOGREG(name.c_str(), LOG_LEVEL_INFO, 0, 10);
}

Slog2Channel::~Slog2Channel()
{
    LOGUNREG();
}

}  // namespace log
}  // namespace generic
