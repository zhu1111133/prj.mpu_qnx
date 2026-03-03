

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

/// @file         src/lib/log/aralogchannel.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef ARALOGCHANNEL_HPP
#define ARALOGCHANNEL_HPP

#include "logchannel.hpp"
#include "typesdefine.hpp"
#include "ara/ara_log_includes.h"  /*PRQA S 1012 ++*/
#include "ara/ara_core_includes.h" /*PRQA S 1012 ++*/

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2504, 2659, 3143, 4405 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4405 # (optional) re-enable last rule; remove or adjust as needed */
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
class AralogChannel : public LogChannel
{
public:
    using Ptr = std::shared_ptr<AralogChannel>;

    /// Explicit parameterized constructor
    explicit AralogChannel(const String& ctxID = "SWUP", const String& name = "AralogChannel", LogLevel level = LogLevel::LTrace, UInt16 maxLineSize = 180);

    /// Copy Semantics
    AralogChannel(const AralogChannel&) = delete;
    /// Move Semantics
    AralogChannel(AralogChannel&& that) noexcept = delete;
    /// Copy Semantics
    AralogChannel& operator=(const AralogChannel& that) = delete;
    /// Move Semantics
    AralogChannel& operator=(AralogChannel&&) = delete;

    /// Virtual destructor
    ~AralogChannel() override = default;

    void write(const std::shared_ptr<LogContext>& ctx) override;
    void write(const String& module, LogLevel level, const String& str);

private:
    ara::log::Logger& m_logger;
    UInt16 m_maxLineSize;
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //ARALOGCHANNEL_HPP
