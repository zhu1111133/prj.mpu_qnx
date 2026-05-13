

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

/// @file         src/lib/log/logwrapper.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef LOGWRAPPER_HPP
#define LOGWRAPPER_HPP
#include "logcontext.hpp"
#include "logger.hpp"
#include "logcontextcapturer.hpp"
#include "typesdefine.hpp"

// PRQA S 1048 EOF # RB_DEVIATION_PJ-W3_qacpp_1048
// PRQA S 1214 EOF # 1214 using directive
#define PrintLog(level, fmt, ...) LogWrapper::printLog(*Logger::get(), level, bosch::bsw::swupdate::utl::SourceLocation::current(), "", fmt, ##__VA_ARGS__)
#define PrintT(fmt, ...) PrintLog(LogLevel::LTrace, fmt, ##__VA_ARGS__)
#define PrintD(fmt, ...) PrintLog(LogLevel::LDebug, fmt, ##__VA_ARGS__)
#define PrintI(fmt, ...) PrintLog(LogLevel::LInfo, fmt, ##__VA_ARGS__)
#define PrintW(fmt, ...) PrintLog(LogLevel::LWarn, fmt, ##__VA_ARGS__)
#define PrintE(fmt, ...) PrintLog(LogLevel::LError, fmt, ##__VA_ARGS__)

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
class LogWrapper
{
public:
    // PRQA S 2023 EOF # RB_DEVIATION_PJ-W3_qacpp_2023
    static inline void appendLog(LogContextCapturer& log, const Char* fmt)
    {
        log << fmt;
    }

    template <typename First, typename... Args>
    static inline void appendLog(LogContextCapturer& log, const Char* fmt, First&& first, Args&&... args)
    {
        while (*fmt) {
            if (*fmt == '%' && *(++fmt) != '%') {
                log << std::forward<First>(first);
                appendLog(log, ++fmt, args...);
                return;
            }
            log << *fmt++;
        }
    }

    template <typename... Args>
    static void printLog(Logger& logger, LogLevel level, const Char* file, const Char* function, UInt32 line, const Char* module, const Char* fmt, Args&&... args)
    {
        LogContextCapturer log{logger, level, file, function, line, module};
        appendLog(log, fmt, args...);
    }

    template <typename... Args>
    static void printLog(Logger& logger, LogLevel level, const utl::SourceLocation& location, const Char* module, const Char* fmt, Args&&... args)
    {
        LogContextCapturer log{logger, level, location, module};
        appendLog(log, fmt, args...);
    }
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //LOGWRAPPER_HPP
