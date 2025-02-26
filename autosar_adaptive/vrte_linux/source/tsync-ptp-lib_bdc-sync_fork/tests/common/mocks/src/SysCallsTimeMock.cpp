
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "mocks/include/SysCallsTimeMock.h"

#include <fcntl.h>
#include <stdarg.h>
#include <sys/mman.h>
#include <unistd.h>

using namespace bosch::vrte::tsync;
namespace bosch {
namespace vrte {
namespace tsync {

int OsClockGetTime(clockid_t clk_id, timespec* tp) {
    return time_mock->OsClockGetTime(clk_id, tp);
}

}  // namespace tsync
}  // namespace vrte
}  // namespace bosch
