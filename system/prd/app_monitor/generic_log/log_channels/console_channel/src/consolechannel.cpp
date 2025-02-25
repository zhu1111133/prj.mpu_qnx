#include <iostream>

#include "consolechannel.hpp"
#include "logger.hpp"

namespace generic
{
namespace log
{
void ConsoleChannel::write(const std::shared_ptr<LogContext> &ctx)
{
    if (level_ > ctx->getLogLevel()) {
        return;
    }
    std::lock_guard<std::mutex> lock(mutex_);

    format(std::cout, ctx);
}

ConsoleChannel::ConsoleChannel(const String &name, LogLevel level)
    : LogChannel(name, level)
{
}

}  // namespace log
}  // namespace generic