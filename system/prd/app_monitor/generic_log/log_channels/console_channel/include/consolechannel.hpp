#ifndef CONSOLECHANNEL_HPP
#define CONSOLECHANNEL_HPP

#include "logchannel.hpp"

namespace generic
{
namespace log
{
class ConsoleChannel : public LogChannel
{
public:
    using Ptr = std::shared_ptr<ConsoleChannel>;

    /// Explicit parameterized constructor
    explicit ConsoleChannel() noexcept = default;

    explicit ConsoleChannel(const String &name = "ConsoleChannel", LogLevel level = LogLevel::LTrace);
    /// Copy Semantics
    ConsoleChannel(const ConsoleChannel&) = default;
    /// Move Semantics
    ConsoleChannel(ConsoleChannel&& that) noexcept = default;
    /// Copy Semantics
    ConsoleChannel& operator=(const ConsoleChannel& that) = default;
    /// Move Semantics
    ConsoleChannel& operator=(ConsoleChannel&&) = default;

    void write(const std::shared_ptr<LogContext> &ctx) override;

public:
    ~ConsoleChannel() override = default;

private:
    std::mutex mutex_{};
};

}  // namespace log
}  // namespace generic

#endif  //CONSOLECHANNEL_HPP
