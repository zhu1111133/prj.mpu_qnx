/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <cstdint>
#include <type_traits>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/steady_clock.h"


using ::testing::Eq;
using ::testing::Not;
using ::testing::NotNull;
using ::testing::Ref;

/// @brief SteadyClock Class Unit Test
///
/// @defgroup SteadyClock_Unit_Test SteadyClock Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SteadyClockTest
///     :id: TS_UNIT_STEADYCLOCK
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_STEADYCLOCK
///     :tests: SWS_CORE_06401, SWS_CORE_06431, SWS_CORE_06412, SWS_CORE_06413, SWS_CORE_06411, SWS_CORE_06414, SWS_CORE_06432, SWS_CORE_11800, SC_ARA_CORE_SteadyClock
///
///     **Test Scope**
///
///     | SteadyClock class existence, data members and method behaviours are verified.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: SteadyClock_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

/// @addtogroup SteadyClock_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the StadyClock class is_steady parameter is true, indicating monotonicity.
///
/// @endverbatim

TEST(SteadyClockTest, isSteady) {
    constexpr bool isSteady = ara::core::SteadyClock::is_steady;
    EXPECT_TRUE(isSteady);
}

/// @addtogroup SteadyClock_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the number of ticks in the clock’s duration is represented by an unsigned integer that is 64 bits
///      wide.
///
/// @endverbatim

TEST(SteadyClockTest, repType) {
    EXPECT_EQ(true, (std::is_same<ara::core::SteadyClock::rep, std::int64_t>::value));
}

/// @addtogroup SteadyClock_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the representation of clock tick period is of type std::ratio<1, 1000000000>.
///
/// @endverbatim

TEST(SteadyClockTest, period) {
    EXPECT_EQ(true, (std::is_same<ara::core::SteadyClock::period, std::nano>::value));
}

/// @addtogroup SteadyClock_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the SteadyClock class Time interval representation type.
///
/// @endverbatim

TEST(SteadyClockTest, duration) {
    using rep = std::int64_t;
    using period = std::nano;
    EXPECT_EQ(true, (std::is_same<ara::core::SteadyClock::duration, std::chrono::duration<rep, period>>::value));
}

/// @addtogroup SteadyClock_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify representation of a SteadyClock class time point derived from std::chrono::time_point.
///
/// @endverbatim

TEST(SteadyClockTest, timePoint) {
    using duration = std::chrono::duration<std::int64_t, std::nano>;
    EXPECT_EQ(true, (std::is_same<ara::core::SteadyClock::time_point,
                                  std::chrono::time_point<ara::core::SteadyClock, duration>>::value));
}

/// @addtogroup SteadyClock_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that a time point representing the current time instant is returned using the now() API.
///
///
/// @endverbatim

TEST(SteadyClockTest, currentTime) {
    auto const stdTime =
        std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    auto const coreTime =
        std::chrono::duration_cast<std::chrono::seconds>(ara::core::SteadyClock::now().time_since_epoch()).count();

    EXPECT_EQ(stdTime, coreTime);
}
