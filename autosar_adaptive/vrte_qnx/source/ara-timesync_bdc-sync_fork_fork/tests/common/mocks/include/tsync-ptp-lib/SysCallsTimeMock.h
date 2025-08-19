// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#ifndef TIMESYNC_PTP_LIB_SYSCALLSTIMEMOCK_H
#define TIMESYNC_PTP_LIB_SYSCALLSTIMEMOCK_H

#include <gmock/gmock.h>
#include <semaphore.h>

namespace bosch {
namespace vrte {
namespace tsync {

class SysCallsTimeMock {
   public:
    MOCK_METHOD2(OsClockGetTime, int(clockid_t clk_id, timespec* tp));

    ~SysCallsTimeMock() = default;
};

// Declare the mock object and initialize it in the test module
// extern std::unique_ptr<::testing::NiceMock<SysCallsTimeMock>> time_mock;
extern std::unique_ptr< testing::NiceMock< SysCallsTimeMock> > time_mock;
}  // namespace tsync
}  // namespace vrte
}  // namespace bosch

#endif  // TIMESYNC_PTP_LIB_SYSCALLSTIMEMOCK_H
