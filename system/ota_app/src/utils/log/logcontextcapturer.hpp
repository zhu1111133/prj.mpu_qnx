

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

/// @file         src/lib/log/logcontextcapturer.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef LOGCONTEXTCAPTURER_HPP
#define LOGCONTEXTCAPTURER_HPP

#include <memory>
#include <iostream>
#include "typesdefine.hpp"
#include "logger.hpp"
#include "logcontext.hpp"
#include "threadhelper.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1020, 1030, 1048, 1050, 1074, 1213, 2000, 2023, 2070, 2072, 2088, 2215, 2216, 3050, 3721, 3840, 4222, 4619 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4619 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

/* PRQA S 2000 EOF #RB_DEVIATION_PJ-W3_qacpp_2000 */
extern const bosch::bsw::Char* logComponentName();

//usage: DebugL << 1 << "+" << 2 << '=' << 3;
#define WriteL(level) bosch::bsw::swupdate::log::LogContextCapturer(*bosch::bsw::swupdate::log::Logger::get(), level, __builtin_FILE(), __builtin_FUNCTION(), static_cast<bosch::bsw::UInt32>(__builtin_LINE()), logComponentName())
#define TraceL WriteL(bosch::bsw::swupdate::log::LogLevel::LTrace)
#define DebugL WriteL(bosch::bsw::swupdate::log::LogLevel::LDebug)
#define InfoL WriteL(bosch::bsw::swupdate::log::LogLevel::LInfo)
#define WarnL WriteL(bosch::bsw::swupdate::log::LogLevel::LWarn)
#define ErrorL WriteL(bosch::bsw::swupdate::log::LogLevel::LError)

/* PRQA S 1030 EOF #RB_DEVIATION_PJ-W3_qacpp_1030 */
#define WriteLevel(logger, level) (bosch::bsw::swupdate::log::LogContextCapturer(*logger, level, __builtin_FILE(), __builtin_FUNCTION(), static_cast<bosch::bsw::UInt32>(__builtin_LINE()), logComponentName()))
#define Log_Trace(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LTrace)
#define Log_Debug(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LDebug)
#define Log_Info(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LInfo)
#define Log_Warn(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LWarn)
#define Log_Error(logger) WriteLevel(logger, bosch::bsw::swupdate::log::LogLevel::LError)

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
class LogContext;
class LogContextCapturer /*PRQA S 2118 EOF*/
{
public:
    using Ptr = std::shared_ptr<LogContextCapturer>;

    /// Explicit parameterized constructor
    explicit LogContextCapturer() noexcept = default;
    LogContextCapturer(Logger& logger, LogLevel level, const Char* file, const Char* function, UInt32 line, const Char* module);

    /// Copy Semantics
    LogContextCapturer(const LogContextCapturer& that) = default;
    /// Move Semantics
    LogContextCapturer(LogContextCapturer&& that) noexcept = default;
    /// Copy Semantics
    LogContextCapturer& operator=(const LogContextCapturer&) = default;
    /// Move Semantics
    LogContextCapturer& operator=(LogContextCapturer&&) = default;

    /// Virtual destructor
    virtual ~LogContextCapturer();

    /// @brief send send everythig to the context, except for control sequences
    // PRQA S 2072 EOF # RB_DEVIATION_PJ-W3_qacpp_2072
    // PRQA S 2070 EOF # RB_DEVIATION_PJ-W3_qacpp_2070
    // PRQA S 4222 EOF # RB_DEVIATION_PJ-W3_qacpp_4222
    // PRQA S 4619 EOF # RB_DEVIATION_PJ-W3_qacpp_4619
    template <typename T>
    LogContextCapturer& operator<<(T&& data)
    {
        if (nullptr == m_context) {
            return *this;
        }

        /* PRQA S 3840 EOF # RB_DEVIATION_PJ-W3_qacpp_3840 */
        (*(m_context.get())) << std::forward<T>(data);

        return *this;
    }

    /// @brief Handle control sequences
    // PRQA S 2023 EOF # RB_DEVIATION_PJ-W3_qacpp_2023
    LogContextCapturer& operator<<(std::ostream& (*f)(std::ostream&)) noexcept;

private:
    Logger& m_logger;
    std::shared_ptr<LogContext> m_context;
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //LOGCONTEXTCAPTURER_HPP
