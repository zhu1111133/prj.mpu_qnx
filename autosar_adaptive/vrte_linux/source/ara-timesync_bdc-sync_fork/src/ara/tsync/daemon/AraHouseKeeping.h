// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_ARAHOUSEKEEPING_H_
#define ARA_TSYNC_ARAHOUSEKEEPING_H_

#include "ara/exec/execution_client.h"

namespace ara {
namespace tsync {

class AraHouseKeeping {
   public:
    AraHouseKeeping(void) /* noexcept */ {};
    ~AraHouseKeeping() /* noexcept */ {};
    AraHouseKeeping(const AraHouseKeeping&) = delete;
    AraHouseKeeping& operator=(const AraHouseKeeping&) = delete;
    void InitCore(void);
    void NotifyExecutionManager(ara::exec::ExecutionState executionState);
    void DeinitCore(void);
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_ARAHOUSEKEEPING_H_
