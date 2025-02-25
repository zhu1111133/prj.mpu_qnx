#ifndef LOG_CHANNELS_SLOG2_CHANNEL_INCLUDE_SLOG2CHANNEL_HPP
#define LOG_CHANNELS_SLOG2_CHANNEL_INCLUDE_SLOG2CHANNEL_HPP

#include "logchannel.hpp"

namespace generic
{
namespace log
{
class Slog2Channel : public LogChannel
{
public:
    using Ptr = std::shared_ptr<Slog2Channel>;

    /// Explicit parameterized constructor
    explicit Slog2Channel() noexcept = default;

    explicit Slog2Channel(const String &name = "Slog2Channel", LogLevel level = LogLevel::LTrace);
    /// Copy Semantics
    Slog2Channel(const Slog2Channel&) = default;
    /// Move Semantics
    Slog2Channel(Slog2Channel&& that) noexcept = default;
    /// Copy Semantics
    Slog2Channel& operator=(const Slog2Channel& that) = default;
    /// Move Semantics
    Slog2Channel& operator=(Slog2Channel&&) = default;

    void write(const std::shared_ptr<LogContext> &ctx) override;

public:
    ~Slog2Channel() override;
};

}  // namespace log
}  // namespace generic

#endif  //LOG_CHANNELS_SLOG2_CHANNEL_INCLUDE_SLOG2CHANNEL_HPP
