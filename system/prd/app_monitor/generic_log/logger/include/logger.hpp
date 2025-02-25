#ifndef LOGGER_INCLUDE_LOGGER_HPP
#define LOGGER_INCLUDE_LOGGER_HPP
#include <memory>

#include "logcontext.hpp"

namespace generic
{
namespace log
{
class LogChannel;

class Logger final
{
public:
    /// Explicit parameterized constructor
    explicit Logger() noexcept = default;

    /// Copy Semantics
    Logger(const Logger&) = default;
    /// Move Semantics
    Logger(Logger&& that) noexcept = default;
    /// Copy Semantics
    Logger& operator=(const Logger& that) = default;
    /// Move Semantics
    Logger& operator=(Logger&&) = default;

    ~Logger() = default;

    /**
	 * @brief Add log channel for log output
	 * @param _channel
	 */
    void add(const std::shared_ptr<LogChannel> &channel);

    /**
	 * @brief delete channel use channel name
	 * @param _name
	 */
    void del(const String &name);

    /**
	 * @brief set log level
	 * @param _level
	 */
    void setLevel(LogLevel level);

    void write(const std::shared_ptr<LogContext> &ctx);

private:
    Map<String, std::shared_ptr<LogChannel>> channels_;
};

}  // namespace log
}  // namespace generic

#endif  // LOGGER_INCLUDE_LOGGER_HPP
