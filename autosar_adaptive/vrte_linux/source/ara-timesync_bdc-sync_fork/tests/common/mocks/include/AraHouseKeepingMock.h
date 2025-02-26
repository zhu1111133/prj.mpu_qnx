// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_ARAHOUSEKEEPINGMOCK_H_
#define ARA_TSYNC_ARAHOUSEKEEPINGMOCK_H_

#include <gmock/gmock.h>

#include "ara/exec/execution_client.h"

namespace ara {
namespace tsync {

class AraHouseKeepingMock {
   public:
    MOCK_METHOD0(InitCore, void(void));
    MOCK_METHOD1(NotifyExecutionManager, void(ara::exec::ExecutionState executionState));
    MOCK_METHOD0(DeinitCore, void(void));
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_ARAHOUSEKEEPINGMOCK_H_
