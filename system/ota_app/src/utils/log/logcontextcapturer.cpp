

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

/// @file         src/lib/log/logcontextcapturer.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "logcontextcapturer.hpp"
#include "logcontext.hpp"
#include "logchannel.hpp"

// PRQA S 1509 EOF # RB_DEVIATION_PJ-W3_rcma_1509
const bosch::bsw::Char* logComponentName()
{
    // coco begin validated: logComponentName() is a global function not called in UT context
    return "";
    // coco end
}
namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
// PRQA S 2023 EOF # RB_DEVIATION_PJ-W3_qacpp_2023
// PRQA S 4222 EOF # RB_DEVIATION_PJ-W3_qacpp_4222
// PRQA S 4619 EOF # RB_DEVIATION_PJ-W3_qacpp_4619
LogContextCapturer& LogContextCapturer::operator<<(std::ostream& (*f)(std::ostream&)) noexcept
{
    try {
        std::ignore = f;
        if (nullptr == m_context) {
            return *this;
        }
        m_logger.write(m_context);
        m_context.reset();
        return *this;
    }
    // coco begin validated: defensive catch in noexcept function -- logger write operations do not throw in UT
    catch (...) {
        return *this;
    }
    // coco end
}
LogContextCapturer::LogContextCapturer(Logger& logger, LogLevel level, const Char* file, const Char* function, UInt32 line, const Char* module)
    : m_logger{logger}
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    , m_context{std::make_shared<LogContext>(level, file, function, line, module)}
{
}

LogContextCapturer::LogContextCapturer(Logger& logger, LogLevel level, const utl::SourceLocation& location, const Char* module)
    : LogContextCapturer{logger, level, location.getFilename(), location.getFunction(), location.getLine(), module}
{
}

LogContextCapturer::~LogContextCapturer()
{
    *this << std::endl;
}
}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
