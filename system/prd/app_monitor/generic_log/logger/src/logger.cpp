#include "typesdefine.hpp"
#include "logger.hpp"
#include "logchannel.hpp"

namespace generic
{
namespace log
{
void Logger::write(const LogContext::Ptr &ctx)
{
    for (const auto& channel : channels_) {
        channel.second->write(ctx);
    }
}

void Logger::add(const std::shared_ptr<LogChannel> &channel)
{
    channels_[channel->getChannelName()] = channel;
}

void Logger::del(const String &name)
{
    const auto ignored = channels_.erase(name);
    static_cast<void>(ignored);
}

void Logger::setLevel(LogLevel level)
{
    for (const auto& channel : channels_) {
        channel.second->setLogLevel(level);
    }
}

}  // namespace log
}  // namespace generic

