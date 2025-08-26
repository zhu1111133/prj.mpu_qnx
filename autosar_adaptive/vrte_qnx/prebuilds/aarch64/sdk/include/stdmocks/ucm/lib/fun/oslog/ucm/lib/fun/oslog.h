//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/fun/c_oslog/ucm/lib/fun/oslog.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FUN__OSLOG_H_
#define UCMS_PLATFORM__UCM_LIB_FUN__OSLOG_H_

#include "ucm/lib/fun/abort.h"

namespace bosch {
namespace vrte {
namespace ucm {

inline void oslog_init(const char*) noexcept {}

inline void oslog_fini() noexcept {}

inline void oslog_info(const char*) noexcept {}

inline void oslog_error(const char*) noexcept {}

inline void oslog_debug(const char*) noexcept {}

inline void oslog_abort(const char*) noexcept {}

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
