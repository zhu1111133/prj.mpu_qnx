//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         VRTE_UT/stdmocs/ucm/lib/log/logger-simple/ucm/lib/log/class_logger.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_log

#ifndef UCMS_PLATFORM__UCM_LIB_LOG__CLASS_LOGGER_H_
#define UCMS_PLATFORM__UCM_LIB_LOG__CLASS_LOGGER_H_

#include <cstddef>
#include <cstdint>

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/log/stream.h"
#include "ucm/lib/log/logger.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace log {

class ClassLogger
{
protected:
    explicit ClassLogger() = default;

    explicit ClassLogger(fun::string&&) noexcept {}

public:

    ClassLogger(ClassLogger&&)      = default;
    ClassLogger(const ClassLogger&) = default;

    ClassLogger& operator=(ClassLogger&&)      = default;
    ClassLogger& operator=(const ClassLogger&) = default;

    virtual ~ClassLogger() = default;

    virtual const char* log_prefix() const noexcept
    { return ""; }

    Stream
    log_info(fun::source_location sl = fun::source_location::current())
    { (void)sl; return Stream{}; }

    Stream
    log_error(fun::source_location sl = fun::source_location::current())
    { (void)sl; return Stream(); }

    Stream
    log_error(const err::Error&,
              fun::source_location sl = fun::source_location::current())
    { (void)sl; return Stream(); }

    Stream
    log_debug(fun::source_location sl = fun::source_location::current())
    { (void)sl; return Stream(); }

    Stream
    log_fatal(fun::source_location sl = fun::source_location::current())
    { (void)sl; return Stream(); }

    Stream
    log_message(const Logger::Level,
                fun::source_location sl = fun::source_location::current())
    { (void)sl; return Stream(); }
};

}  // namespace log
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_LOG__CLASS_LOGGER_H_
