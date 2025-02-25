#ifndef LOGCONTEXT_HPP
#define LOGCONTEXT_HPP

#include <sstream>
#include <memory>

#include "typesdefine.hpp"

namespace generic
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

static const Map<LogLevel, Array<String, 3>> LOG_CONST_TABLE{
    {LogLevel::LTrace,  {"\033" "[44;37m", "\033" "[34m", "T"}},
    {LogLevel::LDebug,  {"\033" "[42;37m", "\033" "[32m", "D"}},
    {LogLevel::LInfo,   {"\033" "[46;37m", "\033" "[36m", "I"}},
    {LogLevel::LWarn,   {"\033" "[43;37m", "\033" "[33m", "W"}},
    {LogLevel::LError,  {"\033" "[41;37m", "\033" "[31m", "E"}},
};

static const String CLEAR_COLOR{"\033" "[0m"};
/**
 * @brief LogContext include the information about log
 */
class LogContext : public std::ostringstream
{
public:
    friend class LogChannel; /*PRQA S 2107 ++ #RB_DEVIATION_PJ-W3_qacpp_2107*/

    using Ptr = std::shared_ptr<LogContext>;

    LogContext(const LogLevel level, const Char *file, const Char *function, UInt32 line, const Char *module);

public:
    /**
	 * @brief get log color table
	 * @param _level
	 * @return
	 */
    static const Array<String, 3>& getColorTable(LogLevel _level)
    {
        return LOG_CONST_TABLE.at(_level);
    }

    LogLevel getLogLevel() const;
    UInt32 getLine() const;
    const String& getFile() const;
    const String& getFunction() const;
    const String& getModule() const;
    const String& getThreadName() const;

private:
    LogLevel level_;
    String file_;
    String function_;
    UInt32 line_;
    String module_;
    String thread_name_;
};

}  // namespace log
}  // namespace generic

#endif  //LOGCONTEXT_HPP
