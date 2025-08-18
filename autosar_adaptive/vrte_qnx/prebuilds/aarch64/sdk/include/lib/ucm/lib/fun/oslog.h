//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/oslog.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FUN__OSLOG_H_
#define UCMS_PLATFORM__UCM_LIB_FUN__OSLOG_H_

#include <functional>

#ifdef __linux__
#include <sys/types.h>
#else
#include <process.h>
#endif

namespace bosch {
namespace vrte {
namespace ucm {

using OSLogPrinter = std::function<void(const char*, const char*)>;

void set_printer(OSLogPrinter&& printer) noexcept;

void oslog_init(const char* progname) noexcept;
void oslog_fini() noexcept;
void oslog_info(const char* message) noexcept;
void oslog_error(const char* message) noexcept;
void oslog_debug(const char* message) noexcept;

#ifndef UCMS_BUILD_UT
[[noreturn]]
#endif
void oslog_abort(const char* message) noexcept;

template<class P>
void oslog_abort(const char* message, P pred) noexcept
{
    if (pred()) {
        oslog_abort(message);
    }
}

}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FUN__OSLOG_H_

