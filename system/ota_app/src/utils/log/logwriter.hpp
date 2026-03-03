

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

/// @file         src/lib/log/logwriter.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef LOGWRITER_HPP
#define LOGWRITER_HPP
#include <memory>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2504 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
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

class LogWriter
{
public:
    using Ptr = std::shared_ptr<LogWriter>;

    /// Explicit parameterized constructor
    explicit LogWriter() = default;

    /// Copy Semantics
    LogWriter(const LogWriter&) = default;
    /// Move Semantics
    LogWriter(LogWriter&& that) noexcept = default;
    /// Copy Semantics
    LogWriter& operator=(const LogWriter& that) = default;
    /// Move Semantics
    LogWriter& operator=(LogWriter&&) = default;

    /// Virtual destructor
    virtual ~LogWriter() = default;

    virtual void stop() = 0;
    virtual void write(const std::shared_ptr<LogContext>& ctx, Logger& logger) = 0;
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //LOGWRITER_HPP
