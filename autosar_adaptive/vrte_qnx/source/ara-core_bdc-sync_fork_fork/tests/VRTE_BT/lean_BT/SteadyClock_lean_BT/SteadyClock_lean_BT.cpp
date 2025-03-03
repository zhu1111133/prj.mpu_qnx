//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <iostream>
#include <string>
#include <cstring>
#include <sstream>

#include "ara/core/steady_clock.h"
#include "ara/core/initialization.h"

void TestSteadyClockClass() {

    using LeanBTSteadyClock = ara::core::SteadyClock;
    using RepType = std::int64_t;
    using PeriodType = std::nano;

    //using rep = std::int64_t;
    auto is_same_rep = (std::is_same<LeanBTSteadyClock::rep, RepType>::value);

    //using period = std::nano;
    auto is_same_period = (std::is_same<LeanBTSteadyClock::period,PeriodType>::value);

    //using duration = std::chrono::duration<rep, period>;
    auto is_same_duration = (std::is_same<LeanBTSteadyClock::duration, std::chrono::duration<LeanBTSteadyClock::rep, LeanBTSteadyClock::period>>::value);

    //using time_point = std::chrono::time_point<SteadyClock, duration>;
    auto is_same_timepoint = (std::is_same<LeanBTSteadyClock::time_point::clock, LeanBTSteadyClock>::value);

    //static constexpr bool is_steady{true};
    auto is_steadycheck = LeanBTSteadyClock::is_steady;

    //static time_point now() noexcept
    auto time_nowcheck = LeanBTSteadyClock::now();
}

int main() {
    auto ret = ara::core::Initialize(); // After this call, the program is aborted if heap allocations occur see ban_heap library
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Initialize");
    }

    TestSteadyClockClass();
    
    ret = ara::core::Deinitialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Deinitialize");
    }
    return 0;
}
