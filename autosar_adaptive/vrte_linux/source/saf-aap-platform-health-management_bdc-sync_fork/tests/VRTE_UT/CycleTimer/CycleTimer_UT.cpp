//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "CycleTimer.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "posix/MockOsClockInterface.hpp"

using ::testing::_;
using ::testing::Return;

/// @brief To compare two struct timespec objects for equality
///
/// @details Used for comparison of two struct timespec objects
/// within GTest: e.g. EXPECT_EQ(timespec1, timespec2)
/// @remark Must be placed outside of any nested namespace
bool operator==(const struct timespec& a, const struct timespec& b)
{
    return (a.tv_sec == b.tv_sec) && (a.tv_nsec == b.tv_nsec);
}

namespace tests
{
namespace unittests
{

/// @brief Unit Test of CycleTimer class
///
/// @page CycleTimerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CycleTimer_UT
///      :id: TS_CLASS_CYCLETIMER
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_TIMERS
///
///      **Test Scope**
///
///          This unit test suite is used to verify the specified functional behavior of `CycleTimer` class.
///
///      **Test Design**
///
///      Base for all tests is:
///
///      .. doxygenclass:: tests::unittests::CycleTimer_UT
///        :members:
///        :protected-members:
///        :private-members:
///        :project: Platform_Health_Management
///
///      **Test cases**
///
///      .. doxygenpage:: CycleTimerUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class CycleTimer_UT : public ::testing::Test
{
protected:
    /// @brief Mock for system calls (such as clock_nanosleep() or clock_gettime())
    MockOsClockInterface mock_sysclock_;

    /// @brief unit under test (UUT) is bosch::vrte::saf::timers::CycleTimer
    /// @details OS clock interface is given for construction (valid address).
    /// There is a test case available, which verifies the correct behavior,
    /// when giving a nullptr (`CycleTimerInitInvalidOsClockInterface`)
    bosch::vrte::saf::timers::CycleTimer sut_{&mock_sysclock_};

    /// @brief Expect (repeated) calls to clockGetTime with controlled timestamp
    /// @param now[in] The timestamp that is returned on the clockGetTime call
    void expectGetTimeWithTimestamp(struct timespec now = {0, 0})
    {
        EXPECT_CALL(mock_sysclock_, clockGetTime(CLOCK_MONOTONIC, _))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(now), ::testing::Return(0)));
    }
};

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify successful initialization**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke CycleTimer::init() with 500 ns as cycle    |   500 (in nanoseconds)                   |
/// |          | time parameter.                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, CycleTimerInitSuccess)
{
    EXPECT_CALL(mock_sysclock_, clockGetTime(CLOCK_MONOTONIC, _)).WillRepeatedly(Return(0));
    EXPECT_EQ(500, sut_.init(500));
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify a failing initialization if a call to get the initial monotonic clock value fails**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return -1 (error)     |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke CycleTimer::init() with 500 ns             |   500 (in nanoseconds)                   |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, CycleTimerInitClockGetTimeFails)
{
    EXPECT_CALL(mock_sysclock_, clockGetTime(CLOCK_MONOTONIC, _)).WillRepeatedly(Return(-1));
    EXPECT_EQ(-1, sut_.init(500));
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify a failing initialization if invalid cycle time values are given as argument.**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke CycleTimer::init() with 0 ns (invalid)     |  -3 (see return value of init method)    |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Invoke CycleTimer::init() with -10 ns (invalid)   |  -3 (see return value of init method)    |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, CycleTimerInitInvalidInterval)
{
    EXPECT_CALL(mock_sysclock_, clockGetTime(CLOCK_MONOTONIC, _)).WillRepeatedly(Return(0));
    EXPECT_EQ(-3, sut_.init(0));
    EXPECT_EQ(-3, sut_.init(-10));
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify a failing initialization if an invalid OS clock interface is given at construction time of a
/// CycleTimer object.**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with an       |                                          |
/// |          | invalid OS clock interface (nullptr)              |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke CycleTimer::init() with a valid            |  -2 (see return value of init method)    |
/// |          | cycle time (positive integer)                     |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, CycleTimerInitInvalidOsClockInterface)
{
    bosch::vrte::saf::timers::CycleTimer uut{nullptr};

    EXPECT_CALL(mock_sysclock_, clockGetTime(CLOCK_MONOTONIC, _)).WillRepeatedly(Return(0));
    EXPECT_EQ(-2, uut.init(500000000));
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that start() returns false if no timestamp can be obtained.**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  Setup   | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface                                |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  1       | OS clock_gettime mock shall return -1 (failure)   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Invoke CycleTimer::start()                        |  false                                   |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, CycleTimerStartFails_InCaseOfClockError)
{
    // 1
    EXPECT_CALL(mock_sysclock_, clockGetTime(CLOCK_MONOTONIC, _)).WillOnce(Return(-1));
    // 2
    EXPECT_EQ(false, sut_.start());
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the correct increment of the timespec structure used to perform the absolute sleep.**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    | CLOCK_MONOTONIC as first parameter       |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke CycleTimer::init() with                    |  0                                       |
/// |          | 500000000 ns (valid)                              |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Construct a POSIX timespec structure with         |                                          |
/// |          | the first initial value of 500000000 for the      |                                          |
/// |          | tv_nsec element.                                  |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |          | Invoke CycleTimer::calcNextShot()                 | | tv_nsec = 0                            |
/// |          |                                                   | | tv_sec = 1                             |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |          | Invoke CycleTimer::calcNextShot()                 | | tv_nsec = 500000000                    |
/// |          |                                                   | | tv_sec = 1                             |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |          | Invoke CycleTimer::calcNextShot()                 | | tv_nsec = 0                            |
/// |          |                                                   | | tv_sec = 2                             |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, HandleOverflow)
{
    EXPECT_CALL(mock_sysclock_, clockGetTime(CLOCK_MONOTONIC, _)).WillRepeatedly(Return(0));

    EXPECT_EQ(500000000, sut_.init(500000000));
    EXPECT_EQ(true, sut_.start());
    struct timespec ts
    {
        0, 500000000
    };

    EXPECT_EQ(ts, sut_.calcNextShot());

    ts.tv_nsec = 0;
    ts.tv_sec = 1;
    EXPECT_EQ(ts, sut_.calcNextShot());

    ts.tv_nsec = 500000000;
    ts.tv_sec = 1;
    EXPECT_EQ(ts, sut_.calcNextShot());

    ts.tv_nsec = 0;
    ts.tv_sec = 2;
    EXPECT_EQ(ts, sut_.calcNextShot());
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the correct behavior of the sleep() method together with a call to calcNextShot().**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    | CLOCK_MONOTONIC as first parameter       |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_nanosleep mock shall return 0 (success)  | | CLOCK_MONOTONIC as first parameter     |
/// |          |                                                   | | TIMER_ABSTIME as second parameter      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke CycleTimer::init() with                    | 0                                        |
/// |          | 5000 ns (valid)                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Invoke CycleTimer::sleep()                        | 0                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  5       | Invoke CycleTimer::calcNextShot()                 | | tv_nsec 5000                           |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  6       | Invoke CycleTimer::sleep()                        | 0                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, Sleep)
{
    struct timespec ts
    {
    };
    volatile std::atomic<bool> exitFlag{false};
    expectGetTimeWithTimestamp();
    EXPECT_CALL(mock_sysclock_, clockNanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, _, _)).WillRepeatedly(Return(0));

    std::uint64_t timeAfterDeadline = 0;
    EXPECT_EQ(5000, sut_.init(5000));
    EXPECT_EQ(0, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(0, timeAfterDeadline);

    ts.tv_nsec = 5000;
    EXPECT_EQ(ts, sut_.calcNextShot());

    EXPECT_CALL(mock_sysclock_, clockNanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, _, _)).WillRepeatedly(Return(0));
    EXPECT_EQ(0, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(0, timeAfterDeadline);
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that sleep aborts before even started if termination signal is set**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    | CLOCK_MONOTONIC as first parameter       |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke CycleTimer::init() with                    | 0                                        |
/// |          | 5000 ns (valid)                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Invoke CycleTimer::sleep(exitFlag=True)           | Returns EINTR, before actually sleeping  |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, Sleep_AbortDirectlyWhenTerminatingSignalReceived)
{
    expectGetTimeWithTimestamp();
    EXPECT_EQ(5000, sut_.init(5000));

    std::uint64_t timeAfterDeadline = 0;
    volatile std::atomic<bool> exitFlag{true};
    EXPECT_CALL(mock_sysclock_, clockNanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, _, _)).Times(0);
    EXPECT_EQ(EINTR, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(0, timeAfterDeadline);
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that sleep aborts if it is interrupted by a termination signal**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    | CLOCK_MONOTONIC as first parameter       |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | OS clock_nanosleep mock shall return EINTR        | | CLOCK_MONOTONIC as first parameter     |
/// |          | (interrupted by signal)                           | | TIMER_ABSTIME as second parameter      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Invoke CycleTimer::init() with                    | 0                                        |
/// |          | 5000 ns (valid)                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  5       | Invoke CycleTimer::sleep(exitFlag)                | Returns EINTR, sleep was interrupted     |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, Sleep_AbortOnceWhenTerminatingSignalReceived)
{
    expectGetTimeWithTimestamp();
    EXPECT_EQ(5000, sut_.init(5000));

    class MockAtomic
    {
    public:
        MOCK_CONST_METHOD0(load, bool());
    };
    MockAtomic exitFlag;
    std::uint64_t timeAfterDeadline = 0;
    EXPECT_CALL(exitFlag, load()).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(mock_sysclock_, clockNanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, _, _)).WillOnce(Return(EINTR));
    EXPECT_EQ(EINTR, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(0, timeAfterDeadline);
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that sleep continues if interrupted by non-terminating signal**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    | CLOCK_MONOTONIC as first parameter       |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | OS clock_nanosleep mock shall first return EINTR  | | CLOCK_MONOTONIC as first parameter     |
/// |          | (interrupted by signal) and second                | | TIMER_ABSTIME as second parameter      |
/// |          | return 0 (success)                                |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Invoke CycleTimer::init() with                    | 0                                        |
/// |          | 5000 ns (valid)                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  5       | Invoke CycleTimer::sleep(exitFlag=False)          |  Continues sleep after signal, since     |
/// |          |                                                   |  termination flag is false.              |
/// |          |                                                   |  Eventually returns 0.                   |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, Sleep_ContinueInterruptionByNonTerminatingSignal)
{
    expectGetTimeWithTimestamp();
    EXPECT_EQ(5000, sut_.init(5000));

    volatile std::atomic<bool> exitFlag{false};
    std::uint64_t timeAfterDeadline = 0;
    EXPECT_CALL(mock_sysclock_, clockNanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, _, _))
        .WillOnce(Return(EINTR))
        .WillOnce(Return(0));
    EXPECT_EQ(0, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(0, timeAfterDeadline);
}

/// @brief Parameters for parameterized cycle time tests
struct CycleTimerParams
{
    /// @brief Constructor
    /// @param [in] nsInitialTime           The initial timestamp returned by start()
    /// @param [in] nsTimeAfterDeadline     The timestamp returned within the sleep() call
    /// @param [in] expectedNsOverDeadline  The expected amount of time in ns passed the deadline
    CycleTimerParams(std::uint64_t nsInitialTime, std::uint64_t nsTimeAfterDeadline,
                     std::uint64_t expectedNsOverDeadline)
    {
        initialTime.tv_sec = nsInitialTime / bosch::vrte::saf::timers::k_nanoSecondsPerSecond;
        initialTime.tv_nsec = nsInitialTime % bosch::vrte::saf::timers::k_nanoSecondsPerSecond;

        timeAfterDeadline.tv_sec = nsTimeAfterDeadline / bosch::vrte::saf::timers::k_nanoSecondsPerSecond;
        timeAfterDeadline.tv_nsec = nsTimeAfterDeadline % bosch::vrte::saf::timers::k_nanoSecondsPerSecond;

        expectedTimeOverDeadline = expectedNsOverDeadline;
    }

    struct timespec initialTime
    {
    };
    struct timespec timeAfterDeadline
    {
    };
    std::uint64_t expectedTimeOverDeadline{0};
};

class CycleTimer_UT_Parameterized : public CycleTimer_UT, public ::testing::WithParamInterface<CycleTimerParams>
{
};

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that sleep returns nanoseconds over deadline**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  Setup   | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  1       | Initialize with cycle time 5000ns                 | successfully initialized                 |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Start the timer                                   | start successful                         |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Set mocked current time passed the deadline       |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Verify that sleep() reports the                   |                                          |
/// |          | time we are passed the deadline                   |                                          |
/// |          |                                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | Run 1    | Initial timestamp: 0ns                            |                                          |
/// |          | Timestamp after deadline: 5001ns                  | Time over deadline: 1ns                  |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | Run 2    | Initial timestamp: 0ns                            |                                          |
/// |          | Timestamp after deadline: 1'000'005'000ns         | Time over deadline: 1'000'000'000ns      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | Run 3    | Initial timestamp: 1'000'001'000ns                |                                          |
/// |          | Timestamp after deadline: 2'000'000'100ns         | Time over deadline: 999'994'100ns        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | Run 4    | Initial timestamp: 1'000'001'000ns                |                                          |
/// |          | Timestamp after deadline: 2'000'008'000ns         | Time over deadline: 1'000'002'000ns      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | Run 5    | Initial timestamp: 1'000'000'000ns                |                                          |
/// |          | Timestamp after deadline: 2'000'000'000ns         | Time over deadline: 999'995'00ns         |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_P(CycleTimer_UT_Parameterized, Sleep_ReturnsTimerOverDeadline)
{
    const auto param = GetParam();
    struct timespec now = param.initialTime;
    expectGetTimeWithTimestamp(now);

    // 1
    EXPECT_EQ(5000, sut_.init(5000));
    // 2
    EXPECT_EQ(true, sut_.start());
    class MockAtomic
    {
    public:
        MOCK_CONST_METHOD0(load, bool());
    };
    MockAtomic exitFlag;
    EXPECT_CALL(exitFlag, load()).WillRepeatedly(Return(false));
    EXPECT_CALL(mock_sysclock_, clockNanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, _, _)).Times(0);

    // 3
    now = param.timeAfterDeadline;
    expectGetTimeWithTimestamp(now);
    sut_.calcNextShot();

    // 4
    std::uint64_t timeAfterDeadline = 0;
    EXPECT_EQ(bosch::vrte::saf::timers::CycleTimer::kDeadlineAlreadyOver, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(param.expectedTimeOverDeadline, timeAfterDeadline);
}

INSTANTIATE_TEST_CASE_P(
    CycleTimerTests, CycleTimer_UT_Parameterized,
    ::testing::Values(
        // Cycle time is 5000ns
        // initialTime, timeAfterDeadline, nsPassedDeadline
        CycleTimerParams(0, 5001, 1),                                 // 1ns over deadline
        CycleTimerParams(0, 1'000'005'000, 1'000'000'000),            // 1s over deadline
        CycleTimerParams(1'000'001'000, 2'000'000'100, 999'994'100),  // ns after deadline smaller than initial time ns
        CycleTimerParams(1'000'001'000, 2'000'008'000, 1'000'002'000),  // ns after deadline larger than initial time ns
        CycleTimerParams(1'000'000'000, 2'000'000'000, 999'995'000)  // sec after deadline larger than initial time sec
        ));

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Does not calculate time over deadline, if getting timestamp fails**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  Setup   | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  1       | Initialize with cycle time 500ns                  | successfully initialized                 |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Start the timer                                   | start successful                         |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Set mocked clock interface to fail when requesting|                                          |
/// |          | a new timestamp                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Invoke sleep()                                    | invokes clockNanosleep                   |
/// |          |                                                   | and reports 0ns over the deadline        |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, GoesToSleep_IfGettingTimestampFails)
{
    struct timespec now
    {
        0, 0
    };
    EXPECT_CALL(mock_sysclock_, clockGetTime(CLOCK_MONOTONIC, _))
        .Times(2)
        .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(now), ::testing::Return(0)));

    // 1
    EXPECT_EQ(5000, sut_.init(5000));
    // 2
    EXPECT_EQ(true, sut_.start());
    class MockAtomic
    {
    public:
        MOCK_CONST_METHOD0(load, bool());
    };
    MockAtomic exitFlag;
    EXPECT_CALL(exitFlag, load()).WillRepeatedly(Return(false));
    EXPECT_CALL(mock_sysclock_, clockNanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, _, _)).Times(1);

    // 3
    sut_.calcNextShot();

    // 4
    EXPECT_CALL(mock_sysclock_, clockGetTime(CLOCK_MONOTONIC, _))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SetArgPointee<1>(now), ::testing::Return(-1)));
    std::uint64_t timeAfterDeadline = 0;
    EXPECT_EQ(0, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(0, timeAfterDeadline);
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
