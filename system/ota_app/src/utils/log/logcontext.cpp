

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

/// @file         src/lib/log/logcontext.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <iomanip>
#include "logcontext.hpp"
#include "threadhelper.hpp"
#include "timehelper.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
using namespace bosch::bsw::swupdate::utl; /*PRQA S 2519 EOF*/

LogContext::LogContext(LogLevel level, const utl::SourceLocation& location, const Char* module)
    : LogContext{level, location.getFilename(), location.getFunction(), location.getLine(), module}
{
}

LogContext::LogContext(const LogLevel level, const Char* file, const Char* function, UInt32 line, const Char* module)
    : std::basic_ios<char>{}
    , std::ostringstream{} /* PRQA S 4052 EOF #RB_DEVIATION_PJ-W3_qacpp_4052 */
    , m_logLevel{level}
    , m_file{file}
    , m_function{function}
    , m_line{line}
    , m_module{module}
    , m_threadName{ThreadHelper::getThreadName()}
    , m_timeStamp{}
{
    std::ostringstream oss;
    //    oss << TimeHelper::getTimeStr("%Y-%m-%d %H:%M:%S.")
    oss << TimeHelper::Instance().getTimeStr("%H:%M:%S.")
        << std::setw(3)
        << std::setfill('0')
        << TimeHelper::Instance().getCurrentMillisecond() % 1000;
    m_timeStamp = oss.str();
    const UInt64 len = m_module.length();
    constexpr UInt64 maxLength = 13;

    // coco begin validated: module name length branches not all exercised in UT; only len < maxLength path is tested
    if (len > maxLength) {
        m_module = m_module.substr(0, maxLength);
        m_module = "[" + m_module + "]";
    }
    else if (len == maxLength) {
        m_module = "[" + m_module + "]";
    }
    else if (len < maxLength && len > 0) {
        const UInt64 spacenum = maxLength - len;
        m_module = "[" + m_module + "]";
        std::ignore = m_module.insert(m_module.cbegin(), spacenum, ' ');
    }
    else {
    }
    // coco end
}

// const Stream& LogContext::getBuff() const
// {
//     return buff;
// }

LogLevel LogContext::getLogLevel() const
{
    return m_logLevel;
}

UInt32 LogContext::getLine() const
{
    return m_line;
}

const String& LogContext::getFile() const&
{
    return m_file;
}

const String& LogContext::getFunction() const&
{
    return m_function;
}

const String& LogContext::getModule() const&
{
    return m_module;
}

const String& LogContext::getThreadName() const&
{
    return m_threadName;
}

const String& LogContext::getTimeStamp() const&
{
    return m_timeStamp;
}

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
