//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
/// @copyright (c) 2020-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#include <cstdint>
#include <limits>

#include "Timers_OsClock.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "posix/MockTimeLibrary.h"

using namespace bosch::vrte::saf::timers;

namespace tests
{
namespace unittests
{
namespace osclock_ut
{
/// @brief Unit Test of OsClock class
///
/// @page OsClockUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: OsClock_UT
///      :id: TS_UT_OS-CLOCK
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_TIMERS
///      :tags:
///         test_equi_class,
///         test_boundary,
///         no_test_req_based,
///         test_interface,
///         test_fault_inj
///
///      **Test Scope**
///
///          This unit test case is to verify reading of system clock for error and non-error case
///          evaluation of its accuracy.
///
///      **Test Design**
///
///          Google test with mocked interfaces for OsClock class.
///
///      **Test Method Rationales**
///
///          As there are no dedicated requirements for this clock abstraction, requirements based testing method is not
///          applicable.
///
///      **Test cases**
///
///      .. doxygenpage:: OsClockUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class OsClock_UT : public ::testing::Test
{
public:
protected:
    OsClock_UT()
    {
    }
    void SetUp() override
    {
    }
    void TearDown() override
    {
    }
    ~OsClock_UT()
    {
    }

private:
};
/// @page OsClockUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the calculation of system clock**
///
/// ========= ============================================================================== ===========================
/// Test Step         Description                                                            getMonotonicSystemClock()
/// ========= ============================================================================== ===========================
/// 1         Test for system clock calculation with seconds > 0 (987654321),                987654321000000000U
///           nanoseconds = 0
/// 2         Test for system clock calculation with seconds > 0 (987654321),                987654321123456789U
///           nanoseconds between 0 and 1000000000 (123456789)
/// 3         Test for system clock calculation with seconds > 0 (987654321),                987654322234567890U
///           nanoseconds >= 1000000000 (1234567890)
/// 4         Test for system clock calculation with seconds = 0,                            123456789U
///           nanoseconds > 0 (123456789)
/// 5         Test for system clock calculation with
///           seconds = (<NanoSecondType>max()/1000000000U),                                 123456789U
///           nanoseconds = (<NanoSecondType>max() % 1000000000U) - 1
/// 6         Test for system clock calculation with
///           seconds = (<NanoSecondType>max() / 1000000000U),                               <NanoSecondType>max()-1U
///           nanoseconds = (<NanoSecondType>max() % 1000000000U)
/// 7         Test for system clock calculation with
///           seconds = (<NanoSecondType>max() / 1000000000U),                               <NanoSecondType>max()
///           nanoseconds = (<NanoSecondType>max() % 1000000000U) + 1
/// 8         Test for system clock calculation with lowest number of seconds to saturation  0U
///           seconds = (<NanoSecondType>max() / 1000000000U) + 1, nanoseconds = 1
/// 9         Test for get clock time error with seconds = 987654321,                        0U
///           nanoseconds = 123456789                                                        (Due to system clock error)
/// 10        Test for highest possible timespec value which leads to saturation             0U
///           seconds = <NanoSecondType>max(), nanoseconds = 1000000000U - 1U
/// ========= ============================================================================== ===========================
///
/// @endverbatim
/// @}
TEST_F(OsClock_UT, VerifyGetMonotonicSystemClock)
{
    // Test for system clock calculation

    // Clock is valid (result: system clock is updated with valid value)
    mockReturnClockGetTime = 0;

    // case 1: seconds > 0, nanoseconds = 0
    mockTimeSpecSec = 987654321;
    mockTimeSpecNanoSec = 0;
    EXPECT_EQ(OsClock::getMonotonicSystemClock(), 987654321000000000U);

    // case 2: seconds > 0, nanoseconds > 0 and nanoseconds < 1000000000
    mockTimeSpecSec = 987654321;
    mockTimeSpecNanoSec = 123456789;
    EXPECT_EQ(OsClock::getMonotonicSystemClock(), 987654321123456789U);

    // case 3: seconds > 0, nanoseconds > 0 and nanoseconds >= 1000000000
    mockTimeSpecSec = 987654321;
    mockTimeSpecNanoSec = 1234567890;
    EXPECT_EQ(OsClock::getMonotonicSystemClock(), 987654322234567890U);

    // case 4: seconds = 0, nanoseconds > 0
    mockTimeSpecSec = 0;
    mockTimeSpecNanoSec = 123456789;
    EXPECT_EQ(OsClock::getMonotonicSystemClock(), 123456789U);

    // case 5: second highest possible timespec value which does not lead to saturation
    mockTimeSpecSec = static_cast<int64_t>(std::numeric_limits<NanoSecondType>::max() / 1000000000U);
    mockTimeSpecNanoSec = static_cast<int64_t>(std::numeric_limits<NanoSecondType>::max() % 1000000000U) - 1;
    EXPECT_EQ(OsClock::getMonotonicSystemClock(), std::numeric_limits<NanoSecondType>::max() - 1U);

    // case 6: highest possible timespec value which does not lead to saturation
    mockTimeSpecSec = static_cast<int64_t>(std::numeric_limits<NanoSecondType>::max() / 1000000000U);
    mockTimeSpecNanoSec = static_cast<int64_t>(std::numeric_limits<NanoSecondType>::max() % 1000000000U);
    EXPECT_EQ(OsClock::getMonotonicSystemClock(), std::numeric_limits<NanoSecondType>::max());

    // case 7: lowest possible timespec value which leads to saturation -> clock conversion to ns fail
    mockTimeSpecSec = static_cast<int64_t>(std::numeric_limits<NanoSecondType>::max() / 1000000000U);
    mockTimeSpecNanoSec = static_cast<int64_t>(std::numeric_limits<NanoSecondType>::max() % 1000000000U) + 1;
    EXPECT_EQ(OsClock::getMonotonicSystemClock(), 0U);

    // case 8: seconds = lowest possible number of seconds which leads to saturation -> clock conversion to ns fail
    mockTimeSpecSec = static_cast<int64_t>(std::numeric_limits<NanoSecondType>::max() / 1000000000U) + 1;
    mockTimeSpecNanoSec = 1;
    EXPECT_EQ(OsClock::getMonotonicSystemClock(), 0U);

    // case 9: clock is invalid
    // clock is invalid (result: system clock is updated with invalid value)
    mockReturnClockGetTime = -1;
    mockTimeSpecSec = 987654321;
    mockTimeSpecNanoSec = 123456789;
    EXPECT_EQ(OsClock::getMonotonicSystemClock(), 0U);

    // case 10: highest possible timespec value which leads to saturation -> clock conversion to ns fail
    mockReturnClockGetTime = 0;
    mockTimeSpecSec = std::numeric_limits<NanoSecondType>::max();
    mockTimeSpecNanoSec = 1000000000U - 1U;
    EXPECT_EQ(OsClock::getMonotonicSystemClock(), 0U);

    // Googletest is also affected by the posix clock stub for test duration measurement
    // It is mandatory to exit the test with a valid clock value.
    // Note: Correct result of GoogleTest time measurement is not relevant.
    mockReturnClockGetTime = 0;
    mockTimeSpecSec = 1;
    mockTimeSpecNanoSec = 0;
}

}  // namespace osclock_ut
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();
    return testResult;
}
