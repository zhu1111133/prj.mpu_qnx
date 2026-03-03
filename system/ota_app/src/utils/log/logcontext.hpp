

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

/// @file         src/lib/log/logcontext.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef LOGCONTEXT_HPP
#define LOGCONTEXT_HPP

#include <sstream>
#include <memory>

#include "stream.hpp"
#include "typesdefine.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2310, 2313, 2659, 3609, 4404 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4404 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
enum class LogLevel : UInt8
{
    LTrace = 0,
    LDebug,
    LInfo,
    LWarn,
    LError
};

static const Map<LogLevel, std::array<String, 3>> LOG_CONST_TABLE{
    {LogLevel::LTrace, {"\033[44;37m", "\033[34m", "T"}}, /*PRQA S 3636 ++*/
    {LogLevel::LDebug, {"\033[42;37m", "\033[32m", "D"}}, /*PRQA S 3636 ++*/
    {LogLevel::LInfo, {"\033[46;37m", "\033[36m", "I"}},  /*PRQA S 3636 ++*/
    {LogLevel::LWarn, {"\033[43;37m", "\033[33m", "W"}},  /*PRQA S 3636 ++*/
    {LogLevel::LError, {"\033[41;37m", "\033[31m", "E"}}, /*PRQA S 3636 ++*/
};

static const String CLEAR_COLOR{"\033[0m"}; /*PRQA S 3636 ++*/
/**
 * @brief LogContext include the information about log
 */
class LogContext : public std::ostringstream
{
public:
    using Ptr = std::shared_ptr<LogContext>;

    LogContext(const LogLevel level, const Char* file, const Char* function, UInt32 line, const Char* module);

public:
    /**
     * @brief get log color table
     * @param level
     * @return
     */
    static const std::array<String, 3>& getColorTable(LogLevel level)
    {
        return LOG_CONST_TABLE.at(level);
    }

    // const Stream& getBuff() const;
    LogLevel getLogLevel() const;
    UInt32 getLine() const;
    // for fixing qacpp-6.2.0:4619
    void getFile() && = delete;
    void getFunction() && = delete;
    void getModule() && = delete;
    void getThreadName() && = delete;
    void getTimeStamp() && = delete;
    const String& getFile() const&;
    const String& getFunction() const&;
    const String& getModule() const&;
    const String& getThreadName() const&;
    const String& getTimeStamp() const&;

private:
    // Stream buff;
    LogLevel m_logLevel;
    String m_file;
    String m_function;
    UInt32 m_line;
    String m_module;
    String m_threadName;
    String m_timeStamp;
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //LOGCONTEXT_HPP
