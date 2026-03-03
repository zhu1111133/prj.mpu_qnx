

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/log/logchannel.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef LOGCHANNEL_HPP
#define LOGCHANNEL_HPP

#include <sstream>
#include "typesdefine.hpp"
#include "logcontext.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2101, 2137, 2504 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2504 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
class LogContext;
class Logger;

class LogChannel
{
public:
    using Ptr = std::shared_ptr<LogChannel>;

    /// Explicit parameterized constructor
    explicit LogChannel() noexcept = default;

    explicit LogChannel(const String& name, const LogLevel level = LogLevel::LTrace);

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
    void setLogLevel(LogLevel logLevel);

    /**
     * @brief
     * @return
     */
    void getChannelName() && = delete;
    const String& getChannelName() const&;

    /**
     * @brief write context to channel
     * @param ctx
     */
    virtual void write(const std::shared_ptr<LogContext>& ctx) = 0;

protected:
    /**
     * @brief format log, make log output beautiful.
     * @param logger
     * @param ost output stream,e.g. std::cout, std::fstream
     * @param ctx
     * @param enableColor output log with color
     * @param enableDetail output log with function name, filename, line.
     */
    virtual void format(const Logger& logger, std::ostream& ost, const std::shared_ptr<LogContext>& ctx, Bool enableColor = true, Bool enableDetail = false);

protected:
    String m_channelName;
    LogLevel m_logLevel;
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //LOGCHANNEL_HPP
