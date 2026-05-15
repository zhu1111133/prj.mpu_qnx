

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

#include "sourcelocation.hpp"
#include "stream.hpp"
#include "typesdefine.hpp"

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

inline const Map<LogLevel, std::array<String, 3>> LOG_CONST_TABLE{ // PRQA S 1176 # C++17 inline variable is intentional; project requires C++17
    {LogLevel::LTrace, {"\x1B[44;37m", "\x1B[34m", "T"}}, /*PRQA S 3636 ++*/
    {LogLevel::LDebug, {"\x1B[42;37m", "\x1B[32m", "D"}}, /*PRQA S 3636 ++*/
    {LogLevel::LInfo, {"\x1B[46;37m", "\x1B[36m", "I"}},  /*PRQA S 3636 ++*/
    {LogLevel::LWarn, {"\x1B[43;37m", "\x1B[33m", "W"}},  /*PRQA S 3636 ++*/
    {LogLevel::LError, {"\x1B[41;37m", "\x1B[31m", "E"}}, /*PRQA S 3636 ++*/
};

inline const String CLEAR_COLOR{"\x1B[0m"}; /*PRQA S 3636, 1176 ++ # C++17 inline variable is intentional */
/**
 * @brief LogContext include the information about log
 */
class LogContext : public std::ostringstream
{
public:
    using Ptr = std::shared_ptr<LogContext>;

    LogContext(const LogLevel level, const Char* file, const Char* function, UInt32 line, const Char* module);
    LogContext(LogLevel level, const utl::SourceLocation& location, const Char* module);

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
