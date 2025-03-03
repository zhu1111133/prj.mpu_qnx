//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <unistd.h>

#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>
#include <vector>

#include "bosch/vrte/saf/timers/CycleTimeValidator.hpp"
#include "bosch/vrte/saf/timers/CycleTimer.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "posix/MockOsClockInterface.hpp"
#include "posix/MockTimeLibrary.h"

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgPointee;
using namespace bosch::vrte::saf;
using namespace bosch::vrte::saf::timers;

namespace tests
{
namespace componenttests
{

/// @brief Timer Component Test
///
/// @page TimerCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Timer_SCT
///      :id: TS_COMPONENT_TIMER
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_TIMERS
///
///      **Test Scope**
///
///          This component test is focusing on Timer component.
///          The Timer component is treated as a black box.
///          Construction of CycleTimer and cycleTimerValidator is tested as well as the interaction
///          via the OsClockInterface.
///
///      **Test Design**
///
///          The timer component is tested as-is with the exception that we use mocks for the
///          device interaction with POSIX timers.
///
///      **Test cases**
///
///      .. doxygenpage:: TimerCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class Timer_SCT : public ::testing::Test
{
public:
    Timer_SCT()
    {
    }
    void SetUp()
    {
        cycleTimer_p = std::make_unique<timers::CycleTimer>(&mock_sysclock_);
    }

    /// @brief Mock for system calls (such as clock_nanosleep() or clock_gettime())
    MockOsClockInterface mock_sysclock_;

    std::unique_ptr<timers::CycleTimer> cycleTimer_p;

    void TearDown()
    {
    }
    ~Timer_SCT()
    {
    }
};

/// @page TimerCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: CycleTimer initialization failure due to invalid timer configuration**
///
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                                  | Expected reaction                      |
/// +=========+==============================================================+========================================+
/// |    1    | Configure a CycleTimer with invalid OS clock interface       | Initialization fails due to invalid    |
/// |         |                                                              | configuration.                         |
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |         |                                                              |                                        |
/// |    2    | Initialize the CycleTimer                                    | Initialization fails due to invalid    |
/// |         |                                                              | timer values.                          |
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// +---------+--------------------------------------------------------------+----------------------------------------+
/// |         |                                                              |                                        |
/// |    3    | Initialize the CycleTimer                                    | Initialization fails due to invalid    |
/// |         |                                                              | monotonic clock value.                 |
/// +---------+--------------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(Timer_SCT, CycleTimerInitializationFailure)
{
    // 1. Check OsClosckInterface object is null
    int64_t f_sleepIntervalNs = 0;
    timers::CycleTimer timer(nullptr);
    ASSERT_EQ(timer.init(f_sleepIntervalNs), -2);

    // 2. check for invalid cycle timer
    f_sleepIntervalNs = 0;
    ASSERT_EQ(cycleTimer_p->init(f_sleepIntervalNs), -3);
    f_sleepIntervalNs = -1;
    ASSERT_EQ(cycleTimer_p->init(f_sleepIntervalNs), -3);
    f_sleepIntervalNs = -100;
    ASSERT_EQ(cycleTimer_p->init(f_sleepIntervalNs), -3);

    // 3. Initialization of monotonic clock value fails
    EXPECT_CALL(mock_sysclock_, clockGetTime(CLOCK_MONOTONIC, _)).WillRepeatedly(Return(-1));
    ASSERT_EQ(-1, cycleTimer_p->init(500));
    ASSERT_EQ(-1, cycleTimer_p->init(1));
    ASSERT_EQ(-1, cycleTimer_p->init(1000000));
    ASSERT_EQ(-1, cycleTimer_p->init(500000000));
}

/// @page TimerCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful CycleTimer initialization with valid time limits**
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |         |                                                           |                                        |
/// |    1    | Configure a CycleTimer and simulate clockGetRes           |                                        |
/// |         |                                                           |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |         |                                                           |                                        |
/// |    2    | Invoke adjustCycleTimeOnClockAccuracy() API to            | Returns 1000000                        |
/// |         | initialize cycletimer with minimum cycletime value        | Monotonic clock accuracy is one        |
/// |         |                                                           | millisecond                            |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    2    | Invoke limitToMaxCycleTime() API with to                  | Returns 60000000000                    |
/// |         | initialize cycletimer with maximum cycletime value        | Maximum cycle time is set to 60 seconds|
/// |         |                                                           |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    4    | Initialize cycletimer with valid cycletime value          | Returns                                |
/// |         |                                                           | Provided time interval                 |
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(Timer_SCT, CycleTimerValueLimit)
{
    // Default monotonic clock accuracy is 1 milliseconds
    int64_t defaultCycleTimeNs{1000000};
    // Current Maximum cycle time is set to 60 seconds
    int64_t maxCycleTimeNs{60000000000};
    int64_t cycleTimeModified{1};

    // 1. Setup CycleTimer
    timers::OsClockInterface osClock{};
    timers::CycleTimer cycleTimer{&osClock};

    // Clock is valid (result: system clock is updated with valid value)
    mockClockGetResReturn = 0;
    // seconds = 0, nanoseconds = 1000000
    mockClockGetResTimeSpecSec = 0;
    mockClockGetResTimeSpecNanoSec = 1000000;

    // 2. Check for the minimum cycle timer limit
    cycleTimeModified *= defaultCycleTimeNs;
    cycleTimeModified = timers::CycleTimeValidator::limitToMaxCycleTime(cycleTimeModified, maxCycleTimeNs);
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimeModified, defaultCycleTimeNs);
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), defaultCycleTimeNs);

    cycleTimeModified = 2 * defaultCycleTimeNs;
    cycleTimeModified = timers::CycleTimeValidator::limitToMaxCycleTime(cycleTimeModified, maxCycleTimeNs);
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimeModified, 2000000);
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), 2000000);

    cycleTimeModified = 3 * defaultCycleTimeNs;
    cycleTimeModified = timers::CycleTimeValidator::limitToMaxCycleTime(cycleTimeModified, maxCycleTimeNs);
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimeModified, 3000000);
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), 3000000);

    // 3. Check for the maximum cycle timer limit
    cycleTimeModified = 60001 * defaultCycleTimeNs;
    ASSERT_EQ(timers::CycleTimeValidator::limitToMaxCycleTime(cycleTimeModified, maxCycleTimeNs), maxCycleTimeNs);
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(maxCycleTimeNs, osClock);
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), maxCycleTimeNs);

    cycleTimeModified = 69002 * defaultCycleTimeNs;
    ASSERT_EQ(timers::CycleTimeValidator::limitToMaxCycleTime(cycleTimeModified, maxCycleTimeNs), maxCycleTimeNs);
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(maxCycleTimeNs, osClock);
    ASSERT_EQ(cycleTimeModified, maxCycleTimeNs);
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), maxCycleTimeNs);

    // 4. Check for the valid cycle timer limit
    cycleTimeModified = 10001 * defaultCycleTimeNs;
    ASSERT_EQ(timers::CycleTimeValidator::limitToMaxCycleTime(cycleTimeModified, maxCycleTimeNs), cycleTimeModified);
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), cycleTimeModified);

    cycleTimeModified = 59999 * defaultCycleTimeNs;
    ASSERT_EQ(timers::CycleTimeValidator::limitToMaxCycleTime(cycleTimeModified, maxCycleTimeNs), cycleTimeModified);
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), cycleTimeModified);

    cycleTimeModified = 60000 * defaultCycleTimeNs;
    ASSERT_EQ(timers::CycleTimeValidator::limitToMaxCycleTime(cycleTimeModified, maxCycleTimeNs), cycleTimeModified);
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), cycleTimeModified);
}

/// @page TimerCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cycle timer sleep for the calculated time interval**
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |         |                                                           |                                        |
/// |    1    | Setup CycleTimer with a valid OsClockINterface and        |                                        |
/// |         | simulate clockGetTime                                     |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |         |                                                           |                                        |
/// |    2    | Initialize cycle timer with time interval of 1 second     | Returns                                |
/// |         |                                                           | Provided time internal                 |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    3    | Calculate next time interval                              | Initialized time interval(1Sec) is     |
/// |         |                                                           | added to the current time stamp        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    4    | Sleep for the calculated time interval                    | Sleeps for 1 Second as the initialized |
/// |         |                                                           | time interval was 1 second             |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    5    | Calculate next time interval                              | Initialized time interval(1Sec) is     |
/// |         |                                                           | added to the current time stamp        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    6    | Sleep for the calculated time interval                    | Sleeps for 1 Second as the initialized |
/// |         |                                                           | time interval was 1 second             |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    7    | Sleep without advancing the deadline.                     |                                        |
/// |         | Simulated clock has passed 200ns since last deadline      | Sleep reports 200ns over deadline      |
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(Timer_SCT, Sleep)
{
    // 1. Setup CycleTimer
    std::uint64_t nsOverDeadline = 0;
    timers::OsClockInterface osClock{};
    timers::CycleTimer cycleTimer{&osClock};
    // Current time interval is 1 Second
    int64_t cycleTimeNsec = {1000000000};

    struct timespec initTimeStamp
    {
    };
    struct timespec timestampaftersleep
    {
    };
    struct timespec nextShotTimeStamp
    {
    };

    // Clock is valid (result: system clock is updated with valid value)
    mockReturnClockGetTime = 0;
    // seconds = 0, nanoseconds = 0
    mockTimeSpecSec = 0;
    mockTimeSpecNanoSec = 0;

    // 2. Initialize CycleTimer
    std::atomic<bool> receivedTerminationSignal{false};
    osClock.clockGetTime(CLOCK_MONOTONIC, &initTimeStamp);
    EXPECT_EQ(cycleTimer.init(cycleTimeNsec), cycleTimeNsec);
    EXPECT_EQ(cycleTimer.start(), true);
    EXPECT_EQ(0, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
    EXPECT_EQ(nsOverDeadline, 0);

    osClock.clockGetTime(CLOCK_MONOTONIC, &timestampaftersleep);
    EXPECT_EQ(initTimeStamp.tv_sec, timestampaftersleep.tv_sec);

    // 3. Calculate next time interval
    nextShotTimeStamp = cycleTimer.calcNextShot();
    EXPECT_EQ(nextShotTimeStamp.tv_sec, timestampaftersleep.tv_sec + 1);

    // 4. Sleeps for the calculated time interval
    EXPECT_EQ(0, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
    EXPECT_EQ(nsOverDeadline, 0);
    // Clock is valid (result: system clock is updated with valid value)
    mockReturnClockGetTime = 0;
    // seconds = 1, nanoseconds = 0
    mockTimeSpecSec = 1;
    mockTimeSpecNanoSec = 0;
    osClock.clockGetTime(CLOCK_MONOTONIC, &timestampaftersleep);
    EXPECT_EQ(nextShotTimeStamp.tv_sec, timestampaftersleep.tv_sec);

    // 5. Calculate next time interval
    nextShotTimeStamp = cycleTimer.calcNextShot();
    EXPECT_EQ(nextShotTimeStamp.tv_sec, timestampaftersleep.tv_sec + 1);

    // 6. Sleeps for the calculated time interval
    EXPECT_EQ(0, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
    EXPECT_EQ(nsOverDeadline, 0);
    // Clock is valid (result: system clock is updated with valid value)
    mockReturnClockGetTime = 0;
    // seconds = 2, nanoseconds = 0
    mockTimeSpecSec = 2;
    mockTimeSpecNanoSec = 0;
    osClock.clockGetTime(CLOCK_MONOTONIC, &timestampaftersleep);
    EXPECT_EQ(nextShotTimeStamp.tv_sec, timestampaftersleep.tv_sec);

    // 7. Sleep without advancing the deadline
    // Clock is valid (result: system clock is updated with valid value)
    mockReturnClockGetTime = 0;
    mockTimeSpecSec = 2;
    mockTimeSpecNanoSec = 200;
    nsOverDeadline = 0;
    EXPECT_EQ(timers::CycleTimer::kDeadlineAlreadyOver, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
    EXPECT_EQ(nsOverDeadline, 200);
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    // delete ifexm::s_mockProcessState_p;

    return result;
}