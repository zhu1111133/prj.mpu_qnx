#include <unistd.h>
#include "logchannel.hpp"
#include "logcontextcapturer.hpp"
#include "logger.hpp"
#include <iomanip>

namespace generic
{
namespace log
{

LogChannel::LogChannel(const String &name, const LogLevel level)
    : channel_name_{name}
    , level_{level}
{
}
void LogChannel::setLogLevel(LogLevel level)
{
    level_ = level;
}

const String& LogChannel::getChannelName() const
{
    return channel_name_;
}

void LogChannel::format(std::ostream &ost, const std::shared_ptr<LogContext> &ctx, Bool enable_color, Bool enable_detail)
{
    if (!enable_detail && ctx->str().empty()) {
        return;
    }

    if (enable_color) {
        ost << std::get<1>(LogContext::getColorTable(ctx->getLogLevel()));
    }

    ost << std::get<2>(LogContext::getColorTable(ctx->getLogLevel()));
    ost << " (" << ctx->getThreadName() << ")";
    ost << " " << std::setw(15) << std::left << ctx->getModule();
    ost << " | ";

    if (enable_detail) {
        ost << ctx->getModule() << "[" << getpid() << "-" << ctx->getThreadName();
        ost << "] " << ctx->getFile() << ":" << ctx->getLine() << " " << ctx->getFunction() << " | ";
    }

    ost << ctx->str();

    if (enable_color) {
        // clear color
        ost << CLEAR_COLOR;
    }
    ost << std::endl;
    ost << std::right;
}

}  // namespace log
}  // namespace generic

