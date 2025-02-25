
#ifndef ARALOGCHANNEL_HPP
#define ARALOGCHANNEL_HPP
#include <memory>
#include "logchannel.hpp"

namespace ara
{
namespace log
{
    class Logger;
}  // namespace log
}  // namespace ara

namespace generic
{
namespace log
{
class AralogChannel : public LogChannel
{
public:
    using Ptr = std::shared_ptr<AralogChannel>;

    /// Explicit parameterized constructor
    explicit AralogChannel(const String &ctxID = "SWUP", const String &name = "AralogChannel", LogLevel level = LogLevel::LTrace);

    /// Copy Semantics
    AralogChannel(const AralogChannel&) = delete;
    /// Move Semantics
    AralogChannel(AralogChannel&& that) noexcept = delete;
    /// Copy Semantics
    AralogChannel& operator=(const AralogChannel& that) = delete;
    /// Move Semantics
    AralogChannel& operator=(AralogChannel&&) = delete;

    ~AralogChannel() override = default;

    void write(const std::shared_ptr<LogContext> &ctx) override;

private:
    ara::log::Logger &logger_;
};

}  // namespace log
}  // namespace generic

#endif  //ARALOGCHANNEL_HPP
