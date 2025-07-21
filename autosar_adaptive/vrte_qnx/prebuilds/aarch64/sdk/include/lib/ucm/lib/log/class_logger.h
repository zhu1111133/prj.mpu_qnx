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

/// @file         ucm/lib/log/class_logger.h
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
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/log/stream.h"
#include "ucm/lib/log/logger.h"

/// @addtogroup bosch_vrte_ucm_lib_log
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace log {

/// @class ClassLogger class_logger.h ucm/lib/log/class_logger.h
/// @ingroup bosch_vrte_ucm_lib_log
/// @brief Provide a class context logging facility.
///
class ClassLogger
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_log__ClassLogger, ctor);
#endif

protected:
    explicit ClassLogger() = default;

    explicit ClassLogger(fun::string&& log_prefix) noexcept;

public:

    ClassLogger(ClassLogger&&)      = default;
    ClassLogger(const ClassLogger&) = default;

    ClassLogger& operator=(ClassLogger&&)      = default;
    ClassLogger& operator=(const ClassLogger&) = default;

    virtual ~ClassLogger() = default;

    virtual const char* log_prefix() const noexcept;

    Stream
    log_info(fun::source_location sloc = fun::source_location::current());

    Stream
    log_error(fun::source_location sloc = fun::source_location::current());

    Stream
    log_error(const err::Error& error,
              fun::source_location sloc = fun::source_location::current());

    Stream
    log_debug(fun::source_location sloc = fun::source_location::current());

    Stream
    log_fatal(fun::source_location sloc = fun::source_location::current());

    Stream
    log_message(const Logger::Level level,
                fun::source_location sloc = fun::source_location::current());
private:
    fun::string log_prefix_{""};
};

}  // namespace log
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_LOG__CLASS_LOGGER_H_
