//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// @copyright (c) 2022 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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

// clang-format off
/// @brief Timer Component Test
///
/// @page TimerCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Timer_SCT
///      :id: TS_CT_TIMER
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_TIMERS
///      :tags:
///         test_equi_class,
///         test_interface,
///         test_fault_inj,
///         test_boundary,
///         no_test_req_based,
///         no_test_SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047
///
///      **Test Scope**
///
///          This component test is focusing on Timer component.
///          Construction of CycleTimer and cycleTimerValidator is tested as well as the interaction
///          via the OsClockInterface.
///
///      **Test Design**
///
///          The timer component is used without modifications. Mocks for the device interaction with POSIX timers.
///
///      **Test Method Rationales**
///
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------------------------+
///        | Functionality                    | Test Method     | Details                                     | Test reference                                                        |
///        +==================================+=================+=============================================+=======================================================================+
///        | Cycle Timer Initialization       | Equivalence,    | | - Error: Invalid OsClosckInterface        | | `CycleTimerInitializationFailureTest`_                              |
///        | init()                           | Fault Injection,| | - Error: Get clock time                   | | `CycleTimerInitializationFailureTest`_                              |
///        |                                  | Interface,      | | - Success (valid Initialization 1ms - 60s)| | `CycleTimerValueLimitTest`_                                         |
///        |                                  | Boundary        | |   - Min value (1ms)                       | |                                                                     |
///        |                                  |                 | |   - Mid value (10.001s)                   | |                                                                     |
///        |                                  |                 | |   - Max value (60s)                       | |                                                                     |
///        |                                  |                 | | - Failure: Invalid cycle time interval    | | `CycleTimerInitializationFailureTest`_                              |
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------------------------+
///        | Cycle Timer Validation           | Equivalence,    | | - Error: Get clock resolution             | | `CycleTimerValidationTest`_                                         |
///        | adjustCycleTimeOnClockAccuracy() | Fault Injection,| | - Success (valid Initialization 1ms - 60s)| |                                                                     |
///        |                                  | Interface,      | |   - Min value (< 1ms, 1ms)                | |                                                                     |
///        |                                  | Boundary        | |   - Mid value (40ms)                      | |                                                                     |
///        |                                  |                 | |   - Max value (60s)                       | |                                                                     |
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------------------------+
///        | Sleep Time                       | Equivalence,    | | - Success (sleeps for time interval)      | | `SleepTimeTest`_                                                    |
///        |                                  | Fault injection,| | - Success (Termination signal)            | |                                                                     |
///        |                                  | Interface,      | | - Error                                   | |                                                                     |
///        |                                  |                 | |    - Get clock time                       | |                                                                     |
///        |                                  |                 | |    - Clock nanosleep                      | |                                                                     |
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------------------------+
///
///      .. note::
///          - ns: NanoSecond
///          - ms: MilliSecond
///          - s: Second
///          - Not testing all boundary values for the Cycle Timer Initialization exhaustively, because the Cycle Timer value cannot be less than 1ms or greater than 60sec,
///            which is validated and verified in DSL.
///          - Requirements which are tagged with ``no_test_`` are not tested here because the functionality is only partly covered by this component 
///            (e.g. getting current time in the context of reporting of checkpoints).
///
///      **Interface Testing**
///
///        +--------------------------------------+-------------------------------------------------+
///        | Interface                            | Test details                                    |
///        +--------------------------------------+-------------------------------------------------+
///        | Component: POSIX Timer               | Used in all test cases                          |
///        |                                      | (Mocked for output check)                       |
///        +--------------------------------------+-------------------------------------------------+
///
///      **Test cases**
///
///      .. doxygenpage:: TimerCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
class Timer_SCT : public ::testing::Test
{
public:
    Timer_SCT()
    {
    }
    ~Timer_SCT()
    {
    }

    void SetUp() override
    {
        cycleTimer_p = std::make_unique<timers::CycleTimer>(&mock_sysclock_);
    }
    void TearDown() override
    {
        mockReturnClockGetTime = 0;
        mockClockGetResReturn = 0;
        mockClockNanoSleepReturn = 0;
    }

    /// @brief Mock for system calls (such as clock_nanosleep() or clock_gettime())
    MockOsClockInterface mock_sysclock_;
    std::unique_ptr<timers::CycleTimer> cycleTimer_p;
};

/// @page TimerCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: CycleTimer initialization failure due to invalid timer configuration**
/// _`CycleTimerInitializationFailureTest`
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |    1    | Configure a CycleTimer with invalid OS clock interface    | Initialization fails due to invalid    |
/// |         |                                                           | configuration.                         |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    2    | Initialize the CycleTimer                                 | Initialization fails due to            |
/// |         |                                                           | clock_gettime POSIX clock error.       |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    3    | Initialize the CycleTimer with(<= 0)                      | Initialization fails due to invalid    |
/// |         |                                                           | cycle time interval.                   |
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Timer_SCT, CycleTimerInitializationFailureTest)
{
    // 1. Check OsClosckInterface object is null
    int64_t f_sleepIntervalNs = 0;
    timers::CycleTimer timer(nullptr);
    ASSERT_EQ(timer.init(f_sleepIntervalNs), -2);

    timers::OsClockInterface osClock{};
    timers::CycleTimer cycleTimer{&osClock};

    // 2. Initialization of monotonic clock get time fails
    // Clock is invalid (result: system clock clock_gettime is updated with error value)
    mockReturnClockGetTime = -1;
    ASSERT_EQ(cycleTimer.init(500), -1);
    ASSERT_EQ(cycleTimer.init(1), -1);
    ASSERT_EQ(cycleTimer.init(1000000), -1);
    ASSERT_EQ(cycleTimer.init(500000000), -1);

    // 3. check for invalid cycle timer
    f_sleepIntervalNs = 0;
    ASSERT_EQ(cycleTimer.init(f_sleepIntervalNs), -3);
    f_sleepIntervalNs = -1;
    ASSERT_EQ(cycleTimer.init(f_sleepIntervalNs), -3);
    f_sleepIntervalNs = -100;
    ASSERT_EQ(cycleTimer.init(f_sleepIntervalNs), -3);
}

/// @page TimerCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful CycleTimer initialization with valid time limits**
/// _`CycleTimerValueLimitTest`
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |         |                                                           |                                        |
/// |    1    | Setup CycleTimer and simulate clockGetRes                 |                                        |
/// |         |                                                           |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    2    | Initialize cycletimer with valid cycletime value          | Returns                                |
/// |         | (1ms, 1.000001ms, 3ms, 10.001s, 59.999s)                  | Provided time interval                 |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    3    | Initialize cycletimer with maximum cycletime value        | Returns 60000000000                    |
/// |         | 60 seconds                                                | Maximum cycle time is set to 60 seconds|
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Timer_SCT, CycleTimerValueLimitTest)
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

    // 2. Check for the valid cycle timer limit
    cycleTimeModified = defaultCycleTimeNs;
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), cycleTimeModified);

    cycleTimeModified = defaultCycleTimeNs + 1;
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), cycleTimeModified);

    cycleTimeModified = 3 * defaultCycleTimeNs;
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), cycleTimeModified);

    cycleTimeModified = 10001 * defaultCycleTimeNs;
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), cycleTimeModified);

    cycleTimeModified = 59999 * defaultCycleTimeNs;
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), cycleTimeModified);

    // 3. Check for the maximum cycle timer limit
    cycleTimeModified = 60000 * defaultCycleTimeNs;
    ASSERT_EQ(cycleTimer.init(cycleTimeModified), maxCycleTimeNs);
}

/// @page TimerCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful CycleTimer validation with valid time limits**
/// _`CycleTimerValidationTest`
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |         |                                                           |                                        |
/// |    1    | Setup CycleTimer and simulate clockGetRes                 |                                        |
/// |         |                                                           |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    2    | Validate the CycleTimer value                             | Initialization fails due to            |
/// |         |                                                           | clock_getres POSIX clock error.        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    3    | Validate cycletimer with cycletime value(0.999999ms)      | Returns                                |
/// |         | less than system clock accuracy(1ms)                      | clock accuracy value(1ms)              |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    4    | Validate cycletimer with valid cycletime value            | Returns                                |
/// |         | (1ms, 1.000001ms, 40ms, 30.001s, 59.999s)                 | Provided time interval                 |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    5    | Invoke adjustCycleTimeOnClockAccuracy() API to            | Returns 60000000000                    |
/// |         | initialize cycletimer with maximum cycletime value        | Maximum cycle time is set to 60 seconds|
/// |         | 60 seconds                                                |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Timer_SCT, CycleTimerValidationTest)
{
    // Default monotonic clock accuracy is 1 milliseconds
    int64_t defaultCycleTimeNs{1000000};
    int64_t cycleTimeModified{1};

    // 1. Setup CycleTimer
    timers::OsClockInterface osClock{};
    timers::CycleTimer cycleTimer{&osClock};

    // 2. Clock is invalid (result: system clock clock_getres is updated with error value)
    mockClockGetResReturn = -1;
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(defaultCycleTimeNs, osClock);
    EXPECT_EQ(cycleTimeModified, -1);

    // Clock is valid (result: system clock is updated with valid value)
    mockClockGetResReturn = 0;
    // seconds = 0, nanoseconds = 1000000
    mockClockGetResTimeSpecSec = 0;
    mockClockGetResTimeSpecNanoSec = 1000000;

    // 3. Check for the valid cycle timer limit
    cycleTimeModified = defaultCycleTimeNs - 1;
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimeModified, defaultCycleTimeNs);

    // 4. Check for the valid cycle timer limit
    cycleTimeModified = defaultCycleTimeNs;
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimeModified, defaultCycleTimeNs);

    cycleTimeModified = defaultCycleTimeNs + 1;
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimeModified, 1000001);

    cycleTimeModified = 40 * defaultCycleTimeNs;
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimeModified, 40000000);

    cycleTimeModified = 30001 * defaultCycleTimeNs;
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimeModified, 30001000000);

    cycleTimeModified = 59999 * defaultCycleTimeNs;
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimeModified, 59999000000);

    // 5. Check for the maximum cycle timer limit
    cycleTimeModified = 60000 * defaultCycleTimeNs;
    cycleTimeModified = timers::CycleTimeValidator::adjustCycleTimeOnClockAccuracy(cycleTimeModified, osClock);
    ASSERT_EQ(cycleTimeModified, 60000000000);
}

/// @page TimerCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cycle timer sleep for the calculated time interval**
/// _`SleepTimeTest`
///
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |Test Step| Description                                               | Expected reaction                      |
/// +=========+===========================================================+========================================+
/// |         |                                                           |                                        |
/// |    1    | Setup CycleTimer with a valid OsClockINterface and        |                                        |
/// |         | simulate clockGetTime                                     |                                        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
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
/// |    8    | Sleep for the calculated time interval                    | Sleep fails due to                     |
/// |         |                                                           | termination signal interruption        |
/// +---------+-----------------------------------------------------------+----------------------------------------+
/// |    9    | Sleep for the calculated time interval                    | Sleep fails due to clock_gettime       |
/// |         |                                                           | clock_nanosleep POSIX clock error      |
/// +---------+-----------------------------------------------------------+----------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Timer_SCT, SleepTimeTest)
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
    // seconds = 2, nanoseconds = 0
    mockTimeSpecSec = 2;
    mockTimeSpecNanoSec = 0;

    // 2. Initialize CycleTimer
    std::atomic<bool> receivedTerminationSignal{false};
    osClock.clockGetTime(&initTimeStamp);
    EXPECT_EQ(cycleTimer.init(cycleTimeNsec), cycleTimeNsec);
    EXPECT_EQ(cycleTimer.start(), 2 * 1000 * 1000 * 1000);  // 2sec
    EXPECT_EQ(0, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
    EXPECT_EQ(nsOverDeadline, 0);

    osClock.clockGetTime(&timestampaftersleep);
    EXPECT_EQ(initTimeStamp.tv_sec, timestampaftersleep.tv_sec);

    // 3. Calculate next time interval
    nextShotTimeStamp = cycleTimer.calcNextShot();
    EXPECT_EQ(nextShotTimeStamp.tv_sec, timestampaftersleep.tv_sec + 1);

    // 4. Sleeps for the calculated time interval
    EXPECT_EQ(0, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
    EXPECT_EQ(nsOverDeadline, 0);
    // Clock is valid (result: system clock is updated with valid value)
    mockReturnClockGetTime = 0;
    // seconds = 3, nanoseconds = 0
    mockTimeSpecSec = 3;
    mockTimeSpecNanoSec = 0;
    osClock.clockGetTime(&timestampaftersleep);
    EXPECT_EQ(nextShotTimeStamp.tv_sec, timestampaftersleep.tv_sec);

    // 5. Calculate next time interval
    nextShotTimeStamp = cycleTimer.calcNextShot();
    EXPECT_EQ(nextShotTimeStamp.tv_sec, timestampaftersleep.tv_sec + 1);

    // 6. Sleeps for the calculated time interval
    EXPECT_EQ(0, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
    EXPECT_EQ(nsOverDeadline, 0);
    // Clock is valid (result: system clock is updated with valid value)
    mockReturnClockGetTime = 0;
    // seconds = 4, nanoseconds = 0
    mockTimeSpecSec = 4;
    mockTimeSpecNanoSec = 0;
    osClock.clockGetTime(&timestampaftersleep);
    EXPECT_EQ(nextShotTimeStamp.tv_sec, timestampaftersleep.tv_sec);

    // 7. Sleep without advancing the deadline
    mockReturnClockGetTime = 0;
    mockTimeSpecSec = 4;
    mockTimeSpecNanoSec = 200;
    nsOverDeadline = 0;
    EXPECT_EQ(timers::CycleTimer::kDeadlineAlreadyOver, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
    EXPECT_EQ(nsOverDeadline, 200);

    // 8. Sleep interrupted by a termination signal
    mockReturnClockGetTime = 0;
    mockTimeSpecSec = 4;
    mockTimeSpecNanoSec = 0;
    nsOverDeadline = 0;
    osClock.clockGetTime(&timestampaftersleep);
    receivedTerminationSignal.store(true);
    EXPECT_EQ(EINTR, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
    receivedTerminationSignal.store(false);

    // 9. Sleep failed due to POSIX clock error
    // Clock is invalid (result: system clock clock_gettime is updated with error value)
    mockReturnClockGetTime = -1;
    mockClockNanoSleepReturn = -1;
    mockTimeSpecSec = 5;
    mockTimeSpecNanoSec = 0;
    nsOverDeadline = 0;
    EXPECT_EQ(-1, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
    mockReturnClockGetTime = 0;

    // Clock is invalid (result: system clock clock_nanosleep is updated with error value)
    nsOverDeadline = 0;
    EXPECT_EQ(-1, cycleTimer.sleep(receivedTerminationSignal, nsOverDeadline));
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    return result;
}