// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef TIMESYNC_PTP_LIB_SYSCALLSTIMEMOCK_H
#define TIMESYNC_PTP_LIB_SYSCALLSTIMEMOCK_H

#include <gmock/gmock.h>
#include <semaphore.h>

namespace bosch {
namespace vrte {
namespace tsync {

class SysCallsTimeMock final {
   public:
    MOCK_METHOD2(OsClockGetTime, int(clockid_t clk_id, timespec* tp));

    ~SysCallsTimeMock() = default;
};

// Declare the mock object and initialize it in the test module
// extern std::unique_ptr<::testing::NiceMock<SysCallsTimeMock>> time_mock;
extern std::unique_ptr<SysCallsTimeMock> time_mock;
}  // namespace tsync
}  // namespace vrte
}  // namespace bosch

#endif  // TIMESYNC_PTP_LIB_SYSCALLSTIMEMOCK_H
