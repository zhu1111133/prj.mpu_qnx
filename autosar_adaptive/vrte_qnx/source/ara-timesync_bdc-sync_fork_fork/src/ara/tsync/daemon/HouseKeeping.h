// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_HOUSEKEEPING_H_
#define ARA_TSYNC_HOUSEKEEPING_H_

#include <signal.h>

namespace ara {
namespace tsync {

class HouseKeeping {
   public:
    HouseKeeping(void) /* noexcept */ {};
    ~HouseKeeping() /* noexcept */ {};
    void InitSignals(void);
};

}  // namespace tsync
}  // namespace ara

// This flag will be set when an exit signal was received
extern sig_atomic_t exitFlag;

#endif  // ARA_TSYNC_HOUSEKEEPING_H_
