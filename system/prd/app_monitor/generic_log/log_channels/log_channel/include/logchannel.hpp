#ifndef LOGCHANNEL_HPP
#define LOGCHANNEL_HPP

#include <sstream>
#include "typesdefine.hpp"
#include "logcontext.hpp"

namespace generic
{
namespace log
{

class LogChannel
{
public:
    using Ptr = std::shared_ptr<LogChannel>;

    /// Explicit parameterized constructor
    explicit LogChannel() noexcept = default;

    explicit LogChannel(const String &name, const LogLevel level = LogLevel::LTrace);

    /// Copy Semantics
    LogChannel(const LogChannel&) = default;
    /// Move Semantics
    LogChannel(LogChannel&& that) noexcept = default;
    /// Copy Semantics
    LogChannel& operator=(const LogChannel& that) = default;
    /// Move Semantics
    LogChannel& operator=(LogChannel&&) = default;

    /// Virtual destructor
    virtual ~LogChannel() = default;

    /**
	 * @brief set log level
	 * @param logLevel
	 */
    void setLogLevel(LogLevel level);

    /**
	 * @brief
	 * @return
	 */
    const String& getChannelName() const;

    /**
	 * @brief write context to channel
	 * @param ctx
	 */
    virtual void write(const std::shared_ptr<LogContext> &ctx) = 0;

protected:
    /**
	 * @brief format log, make log output beautiful.
	 * @param ost output stream,e.g. std::cout, std::fstream
	 * @param ctx
	 * @param enableColor output log with color
	 * @param enableDetail output log with function name, filename, line.
	 */
    virtual void format(std::ostream &ost, const std::shared_ptr<LogContext> &ctx, Bool enable_color = true, Bool enable_detail = false);

protected:
    String channel_name_;
    LogLevel level_;
};

}  // namespace log
}  // namespace generic

#endif  //LOGCHANNEL_HPP
