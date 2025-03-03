#include "log.hpp"

#include "log_channels/console_channel/include/consolechannel.hpp"
#include "log_channels/slog2_channel/include/slog2channel.hpp"

using namespace generic::log;

namespace wdg
{

Logger::Logger()
: logger_()
{
#ifdef LOG_CONSOLE_ENABLED
    ConsoleChannel::Ptr console = std::make_shared<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
    logger_.add(console);
#endif

#ifdef LOG_SLOG2_ENABLED
    Slog2Channel::Ptr slog2 = std::make_shared<Slog2Channel>(String("prd_watchdog"), LogLevel::LInfo);
    logger_.add(slog2);
#endif   
}

static Logger logger;

// static
generic::log::Logger& Logger::log()
{
    return logger.logger_;
}

} // namespace wdg