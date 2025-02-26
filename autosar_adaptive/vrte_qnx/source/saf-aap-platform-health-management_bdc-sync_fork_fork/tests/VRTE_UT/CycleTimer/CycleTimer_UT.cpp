//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "CycleTimer.hpp"
#include "MockTimeConversion.hpp"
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

// clang-format off
/// @brief Unit Test of CycleTimer class
///
/// @page CycleTimerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CycleTimer_UT
///      :id: TS_UT_CYCLETIMER
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_TIMERS
///      :tags:
///         test_equi_class,
///         test_interface,
///         test_fault_inj,
///         test_boundary,
///         no_test_req_based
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
///      **Test Method Rationales**
///
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | Method                  | Test Method     | Details                           | Test case reference                                             |
///        +=========================+=================+===================================+=================================================================+
///        | CycleTimer()            | Interface,      | | - valid osclockinterface        | | `CycleTimerInitSuccess`_                                      |
///        |                         | Equivalence     | | - invalid osclockinterface(null)| | `CycleTimerInitInvalidOsClockInterface`_                      |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | init()                  | Boundary,       | | - Success                       | | `CycleTimerInitSuccess`_                                      |
///        |                         | Fault Injection,| |   - min: 1                      | | `CycleTimerInitSuccess`_                                      |
///        |                         | Interface,      | |   - mid: 20, 500, 1000000       | | `CycleTimerInitSuccess`_                                      |
///        |                         | Equivalence     | |   - max: 59s, 60s, INT64_MAX    | | `CycleTimerInitSuccess`_                                      |
///        |                         |                 | | - Error:                        | |                                                               |
///        |                         |                 | |   - Get clock                   | | `CycleTimerInitClockGetTimeFails`_                            |
///        |                         |                 | |   - invalid osclockinterface    | | `CycleTimerInitInvalidOsClockInterface`_                      |
///        |                         |                 | |   - invalid cycle time (<= 0)   | | `CycleTimerInitInvalidInterval`_                              |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | start()                 | Interface,      | | - Success: ValidClockValues     | | `CycleTimerStart_ValidClockValues`_                           |
///        |                         | Fault Injection | | - Failure: InvalidClockValues   | | `CycleTimerStart_InvalidClockValues`_                         |
///        |                         |                 | | - Error: Get clock time         | | `CycleTimerStartFails_InCaseOfClockError`_                    |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | sleep()                 | Interface,      | | - Success:                      | |                                                               |
///        |                         | Equivalence,    | |   - sleeps for time interval    | | `Sleep`_                                                      |
///        |                         | Fault Injection | |   - Already over deadline       | | `Sleep_ReturnsTimerOverDeadline`_                             |
///        |                         |                 | |   - Termination signal          | | `Sleep_AbortDirectlyWhenTerminatingSignalReceived`_           |
///        |                         |                 | | - Error:                        | |                                                               |
///        |                         |                 | |   - Get clock time              | | `Sleep_AbortWhenClockGetTimeFails`_                           |
///        |                         |                 | |                                 | | `GoesToSleep_IfGettingTimestampFails`_                        |
///        |                         |                 | |   - Clock nanosleep             | | `Sleep_AbortWhenClockNanoSleepFails`_                         |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///        | calcNextShot()          | Interface       | | - Success: increment of timespec| | `HandleOverflow`_                                             |
///        +-------------------------+-----------------+-----------------------------------+-----------------------------------------------------------------+
///
///      .. note::
///          - As there are no dedicated requirements for timer abstraction, requirements based testing method is not applicable.
///
///      **Test cases**
///
///      .. doxygenpage:: CycleTimerUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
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
        EXPECT_CALL(mock_sysclock_, clockGetTime(_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<0>(now), ::testing::Return(0)));
    }
};

class MockAtomic
{
public:
    MOCK_CONST_METHOD0(load, bool());
};

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify successful initialization**
/// _`CycleTimerInitSuccess`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  SETUP   | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  SETUP   | OS clock_gettime mock shall return 0 (success)    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |    1     | Invoke CycleTimer::init() with 1, 20, 500,        |   1, 20, 500, 1000000, INT64_MAX         |
/// |          | 1000000 and INT64_MAX as cycle time parameter.    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, CycleTimerInitSuccess)
{
    EXPECT_CALL(mock_sysclock_, clockGetTime(_)).WillRepeatedly(Return(0));
    // 1
    EXPECT_EQ(1, sut_.init(1));
    EXPECT_EQ(20, sut_.init(20));
    EXPECT_EQ(500, sut_.init(500));
    EXPECT_EQ(1000000, sut_.init(1000000));
    EXPECT_EQ(INT64_MAX, sut_.init(INT64_MAX));
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify a failing initialization if a call to get the initial monotonic clock value fails**
/// _`CycleTimerInitClockGetTimeFails`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  SETUP   | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |    1     | OS clock_gettime mock shall return -1 (error)     |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |    2     | Invoke CycleTimer::init() with 500 ns             |   500 (in nanoseconds)                   |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, CycleTimerInitClockGetTimeFails)
{
    EXPECT_CALL(mock_sysclock_, clockGetTime(_)).WillRepeatedly(Return(-1));
    EXPECT_EQ(-1, sut_.init(500));
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify a failing initialization if invalid cycle time values are given as argument.**
/// _`CycleTimerInitInvalidInterval`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  SETUP   | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |    1     | OS clock_gettime mock shall return 0 (success)    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |    2     | Invoke CycleTimer::init() with <= 0 (invalid)     |  -3 (see return value of init method)    |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, CycleTimerInitInvalidInterval)
{
    EXPECT_CALL(mock_sysclock_, clockGetTime(_)).WillRepeatedly(Return(0));
    // 2
    EXPECT_EQ(-3, sut_.init(0));
    EXPECT_EQ(-3, sut_.init(-10));
    EXPECT_EQ(-3, sut_.init(-1000));
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify a failing initialization if an invalid OS clock interface is given at construction time of a
/// CycleTimer object.**
/// _`CycleTimerInitInvalidOsClockInterface`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |    1     | Create an object of type CycleTimer with an       |                                          |
/// |          | invalid OS clock interface (nullptr)              |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |    2     | Invoke CycleTimer::init() with a valid            |  -2 (see return value of init method)    |
/// |          | cycle time > 0 (positive integer)                 |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, CycleTimerInitInvalidOsClockInterface)
{
    // 1
    bosch::vrte::saf::timers::CycleTimer uut{nullptr};
    // 2
    EXPECT_EQ(-2, uut.init(500000000));
    EXPECT_EQ(-2, uut.init(10000));
    EXPECT_EQ(-2, uut.init(200));
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that start() returns false if no timestamp can be obtained.**
/// _`CycleTimerStartFails_InCaseOfClockError`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  Setup   | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface                                |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |    1     | OS clock_gettime mock shall return -1 (failure)   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |    2     | Invoke CycleTimer::start()                        |  0ns                                     |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, CycleTimerStartFails_InCaseOfClockError)
{
    // 1
    EXPECT_CALL(mock_sysclock_, clockGetTime(_)).WillOnce(Return(-1));
    // 2
    EXPECT_EQ(0U, sut_.start());
}

// CycleTimerStart_<test cases>
class CycleTimer_UT_paramClock
    : public ::testing::WithParamInterface<std::tuple<timespec, bosch::vrte::saf::timers::NanoSecondType>>,
      public CycleTimer_UT
{
};

TEST_P(CycleTimer_UT_paramClock, CycleTimerStart_TimestampValue)
{
    timespec clockValue{std::get<0>(GetParam())};
    bosch::vrte::saf::timers::NanoSecondType expectedTimestamp{std::get<1>(GetParam())};

    EXPECT_CALL(mock_sysclock_, clockGetTime(_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SetArgPointee<0>(clockValue), ::testing::Return(0)));
    EXPECT_EQ(expectedTimestamp, sut_.start());
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that start() returns valid monotonic clock time values.**
/// _`CycleTimerStart_ValidClockValues`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  Setup   | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface                                |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | RUN 0-5  | | Call start() with the following clock values:   | | The following time value is returned:  |
/// |          | |    - 1 ns                                       | |    - 1 ns                              |
/// |          | |    - 2 ns                                       | |    - 2 ns                              |
/// |          | |    - 999 999 999 ns                             | |    - 999 999 999 ns                    |
/// |          | |    - 1 000 000 000 ns                           | |    - 1 000 000 000 ns                  |
/// |          | |    - UINT64_MAX-1 ns                            | |    - UINT64_MAX-1 ns                   |
/// |          | |    - UINT64_MAX  ns                             | |    - UINT64_MAX ns                     |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}

// clang-format off
INSTANTIATE_TEST_SUITE_P(CycleTimerStart_ValidClockValues, CycleTimer_UT_paramClock,
                         testing::Values(std::make_tuple(timespec{0, 1}, 1),
                                         std::make_tuple(timespec{0, 2}, 2),
                                         std::make_tuple(timespec{0, 999'999'999U}, 999'999'999U),
                                         std::make_tuple(timespec{1, 0U}, 1'000'000'000U),
                                         std::make_tuple(timespec{18'446'744'073, 709'551'614U}, UINT64_MAX - 1),
                                         std::make_tuple(timespec{18'446'744'073, 709'551'615U}, UINT64_MAX)),
                         [](const testing::TestParamInfo<CycleTimer_UT_paramClock::ParamType>& info)
                         {
                             std::string name{std::to_string(info.index)};
                             name += "_expectTime_";
                             name += std::to_string(std::get<1>(info.param));
                             name += "_nsec";
                             return name;
                         });
// clang-format on

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that start() returns error in case of unexpected clock time values.**
/// _`CycleTimerStart_InvalidClockValues`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  Setup   | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface                                |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | RUN 0-2  | | Call start() with the following clock values:   | | The following time value is returned:  |
/// |          | |    - 0 ns                                       | |    - 0 ns (error)                      |
/// |          | |    - UINT64_MAX+1 ns                            | |    - 0 ns (error)                      |
/// |          | |    - 9 223 372 036 854 775 807 999 999 999U ns  | |    - 0 ns (error)                      |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(CycleTimerStart_InvalidClockValues, CycleTimer_UT_paramClock,
                         testing::Values(std::make_tuple(timespec{0, 0}, 0),
                                         std::make_tuple(timespec{18'446'744'073, 709'551'616U}, 0),
                                         std::make_tuple(timespec{INT64_MAX, 999'999'999U}, 0)),
                         [](const testing::TestParamInfo<CycleTimer_UT_paramClock::ParamType>& info)
                         {
                             std::string name{std::to_string(info.index)};
                             name += "_clockValue_";
                             name += std::to_string(std::get<0>(info.param).tv_sec);
                             name += "_sec_";
                             name += std::to_string(std::get<0>(info.param).tv_nsec);
                             name += "_nsec";
                             return name;
                         });

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the correct increment of the timespec structure used to perform the absolute sleep.**
/// _`HandleOverflow`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke CycleTimer::init() with                    |  500000000                               |
/// |          | 500000000 ns (valid)                              |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Initialize starting timestamp with                |  500000000ns                             |
/// |          | CycleTimer::start() simulate 500000000ns          |                                          |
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
    struct timespec ts
    {
        0, 500000000
    };
    EXPECT_CALL(mock_sysclock_, clockGetTime(_))
        .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<0>(ts), ::testing::Return(0)));

    EXPECT_EQ(500000000, sut_.init(500000000));
    EXPECT_EQ(500000000, sut_.start());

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
/// _`Sleep`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_nanosleep mock shall return 0 (success)  | TIMER_ABSTIME as first parameter         |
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
    EXPECT_CALL(mock_sysclock_, clockNanosleep(TIMER_ABSTIME, _, _)).WillRepeatedly(Return(0));

    std::uint64_t timeAfterDeadline = 0;
    EXPECT_EQ(5000, sut_.init(5000));
    EXPECT_EQ(0, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(0, timeAfterDeadline);

    ts.tv_nsec = 5000;
    EXPECT_EQ(ts, sut_.calcNextShot());

    EXPECT_CALL(mock_sysclock_, clockNanosleep(TIMER_ABSTIME, _, _)).WillRepeatedly(Return(0));
    EXPECT_EQ(0, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(0, timeAfterDeadline);
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that sleep aborts before even started if termination signal is set**
/// _`Sleep_AbortDirectlyWhenTerminatingSignalReceived`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    |                                          |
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
    std::atomic<bool> exitFlag{true};
    EXPECT_CALL(mock_sysclock_, clockNanosleep(TIMER_ABSTIME, _, _)).Times(0);
    EXPECT_EQ(EINTR, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(0, timeAfterDeadline);
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that sleep aborts if clock nano sleep fails**
/// _`Sleep_AbortWhenClockNanoSleepFails`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return 0 (success)    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | OS clock_nanosleep mock shall return EINTR        | TIMER_ABSTIME as first parameter         |
/// |          | (interrupted by signal)                           |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Invoke CycleTimer::init() with                    | 0                                        |
/// |          | 5000 ns (valid)                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  5       | Invoke CycleTimer::sleep(exitFlag)                | Returns EINTR, clock nano sleep error    |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, Sleep_AbortWhenClockNanoSleepFails)
{
    expectGetTimeWithTimestamp();
    EXPECT_EQ(5000, sut_.init(5000));

    MockAtomic exitFlag;
    std::uint64_t timeAfterDeadline = 0;
    EXPECT_CALL(exitFlag, load()).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(mock_sysclock_, clockNanosleep(_, _, _)).WillOnce(Return(EINTR));
    EXPECT_EQ(EINTR, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(0, timeAfterDeadline);
}

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that sleep aborts if clock nano sleep fails**
/// _`Sleep_AbortWhenClockGetTimeFails`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create an object of type CycleTimer with a valid  |                                          |
/// |          | OS clock interface (mock)                         |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | OS clock_gettime mock shall return -1             |                                          |
/// |          | (interrupted by signal)                           |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke CycleTimer::init() with                    | 0                                        |
/// |          | 5000 ns (valid)                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Invoke CycleTimer::sleep(exitFlag)                | Returns -1, clock get time error         |
/// |          |                                                   | NOTE: clockNanosleep also fails if       |
/// |          |                                                   | the clock get time already failed        |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CycleTimer_UT, Sleep_AbortWhenClockGetTimeFails)
{
    EXPECT_EQ(5000, sut_.init(5000));

    MockAtomic exitFlag;
    std::uint64_t timeAfterDeadline = 0;
    EXPECT_CALL(mock_sysclock_, clockGetTime(_)).WillOnce(Return(-1));
    EXPECT_CALL(mock_sysclock_, clockNanosleep(TIMER_ABSTIME, _, _)).WillOnce(Return(-1));
    EXPECT_EQ(-1, sut_.sleep(exitFlag, timeAfterDeadline));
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
/// _`Sleep_ReturnsTimerOverDeadline`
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
/// | Run 1    | Initial timestamp: 1ns                            |                                          |
/// |          | Timestamp after deadline: 5002ns                  | Time over deadline: 1ns                  |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | Run 2    | Initial timestamp: 1ns                            |                                          |
/// |          | Timestamp after deadline: 1 000 005 001ns         | Time over deadline: 1 000 000 000ns      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | Run 3    | Initial timestamp: 1 000 001 000ns                |                                          |
/// |          | Timestamp after deadline: 2 000 000 100ns         | Time over deadline: 999 994 100ns        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | Run 4    | Initial timestamp: 1 000 001 000ns                |                                          |
/// |          | Timestamp after deadline: 2 000 008 000ns         | Time over deadline: 1 000 002 000ns      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// | Run 5    | Initial timestamp: 1 000 000 000ns                |                                          |
/// |          | Timestamp after deadline: 2 000 000 000ns         | Time over deadline: 999 995 000ns        |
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
    EXPECT_GT(sut_.start(), 0);
    MockAtomic exitFlag;
    EXPECT_CALL(exitFlag, load()).WillRepeatedly(Return(false));
    EXPECT_CALL(mock_sysclock_, clockNanosleep(TIMER_ABSTIME, _, _)).Times(0);

    // 3
    now = param.timeAfterDeadline;
    expectGetTimeWithTimestamp(now);
    sut_.calcNextShot();

    // 4
    std::uint64_t timeAfterDeadline = 0;
    EXPECT_EQ(bosch::vrte::saf::timers::CycleTimer::kDeadlineAlreadyOver, sut_.sleep(exitFlag, timeAfterDeadline));
    EXPECT_EQ(param.expectedTimeOverDeadline, timeAfterDeadline);
}

INSTANTIATE_TEST_SUITE_P(
    CycleTimerTests, CycleTimer_UT_Parameterized,
    ::testing::Values(
        // Cycle time is 5000ns
        // initialTime, timeAfterDeadline, nsPassedDeadline
        CycleTimerParams(1, 5002, 1),                                 // 1ns over deadline
        CycleTimerParams(1, 1'000'005'001, 1'000'000'000),            // 1s over deadline
        CycleTimerParams(1'000'001'000, 2'000'000'100, 999'994'100),  // ns after deadline smaller than initial time ns
        CycleTimerParams(1'000'001'000, 2'000'008'000, 1'000'002'000),  // ns after deadline larger than initial time ns
        CycleTimerParams(1'000'000'000, 2'000'000'000, 999'995'000)  // sec after deadline larger than initial time sec
        ));

/// @page CycleTimerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Does not calculate time over deadline, if getting timestamp fails**
/// _`GoesToSleep_IfGettingTimestampFails`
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
        0, 5000
    };
    EXPECT_CALL(mock_sysclock_, clockGetTime(_))
        .Times(2)
        .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<0>(now), ::testing::Return(0)));

    // 1
    EXPECT_EQ(5000, sut_.init(5000));
    // 2
    EXPECT_GT(sut_.start(), 0);
    MockAtomic exitFlag;
    EXPECT_CALL(exitFlag, load()).WillRepeatedly(Return(false));
    EXPECT_CALL(mock_sysclock_, clockNanosleep(TIMER_ABSTIME, _, _)).Times(1);

    // 3
    sut_.calcNextShot();

    // 4
    EXPECT_CALL(mock_sysclock_, clockGetTime(_))
        .Times(1)
        .WillOnce(::testing::DoAll(::testing::SetArgPointee<0>(now), ::testing::Return(-1)));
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
