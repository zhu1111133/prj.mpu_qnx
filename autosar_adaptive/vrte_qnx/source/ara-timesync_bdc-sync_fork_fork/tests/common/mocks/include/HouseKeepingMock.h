// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_HOUSEKEEPINGMOCK_H_
#define ARA_TSYNC_HOUSEKEEPINGMOCK_H_

#include <gmock/gmock.h>

#include "daemon/HouseKeeping.h"

sig_atomic_t exitFlag = 0;

namespace ara {
namespace tsync {

void HouseKeeping::InitSignals(void)
{
    // do nothing
}

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_HOUSEKEEPINGMOCK_H_