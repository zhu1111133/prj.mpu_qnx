//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <cstdint>
#include <chrono>
#include <ratio>
#include <type_traits>

#include "ara/core/optional.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/steady_clock.h"


using ::testing::Eq;
using ::testing::Not;
using ::testing::NotNull;
using ::testing::Ref;

// are_template_types_similar() is a specialization of std::is_same.
// It tests if 2 types are the same regardless of the template's parameters.
template<typename, typename>
struct are_template_types_similar {
    static constexpr bool value = false;
};

template<
    template<typename...> class T,
    typename... P,
    typename... Q
>
struct are_template_types_similar<T<P...>, T<Q...>> {
    static constexpr bool value = true;
};

template <typename T>
constexpr bool fulfills_clock_requirements() {
    // See https://en.cppreference.com/w/cpp/named_req/Clock

    // T::rep is an arithmetic type
    static_assert(std::is_arithmetic<typename T::rep>::value, "T::rep is not an arithmetic type");
    // T::period is a specialization of std::ratio
    static_assert(std::is_same<typename T::period, std::nano>::value, "T::period is not a specialization of std::ratio");
    // T::duration is std::chrono::duration<T::rep, T::period>
    static_assert(
        std::is_same<typename T::duration, std::chrono::duration<typename T::rep, typename T::period>>::value, "T::duration is not std::chrono::duration<T::rep, T::period>");
    // T::time_point is std::chrono::time_point<T>
    static_assert(std::is_same<typename T::time_point, std::chrono::time_point<T>>::value,"T::time_point is not std::chrono::time_point<T>");
    // T::is_steady() returns const bool
    static_assert(std::is_same<decltype(T::is_steady), const bool>::value, "Return type of T::is_steady() is not const bool");
    // T::now() returns T::time_point
    static_assert(std::is_same<decltype(T::now()), typename T::time_point>::value, "Return type of T::now() is not T::time_point");
    return true;
}

template <typename T>
constexpr bool is_equality_comparable() {
    return std::is_same<decltype(std::declval<T>() == std::declval<T>()), bool>::value;
}

template <typename T>
constexpr bool is_lessthan_comparable() {
    return std::is_same<decltype(std::declval<T>() < std::declval<T>()), bool>::value;
}

template <typename T>
constexpr bool fulfills_numeric_type_requirements() {
    using ClockType = ara::core::SteadyClock;
    using RepType = std::int64_t;
    using PeriodType = std::nano;

    static_assert(!(std::is_reference<T>::value), "T is reference");
    static_assert(!(std::is_pointer<T>::value), "T is pointer");
    static_assert(!(std::is_const<T>::value), "T is const");
    static_assert(!(std::is_volatile<T>::value), "T is volatile");

    static_assert(std::is_same<ClockType::rep, RepType>::value,"ClockType::rep is not RepType");
    static_assert(std::is_same<ClockType::period, PeriodType>::value, "ClockType::period is not PeriodType");
    static_assert(std::is_same<ClockType::duration, std::chrono::duration<ClockType::rep, ClockType::period>>::value, "ClockType::duration is not td::chrono::duration<ClockType::rep, ClockType::period>");
    static_assert(std::is_same<ClockType::time_point::clock, ClockType>::value, "ClockType::time_point::clock is not ClockType");
    static_assert(std::is_same<ClockType::time_point::duration, ClockType::duration>::value,"ClockType::time_point::duration is not ClockType::duration");
    static_assert(are_template_types_similar<typename std::chrono::steady_clock::time_point, typename ClockType::time_point>::value, "std::chrono::steady_clock::time_point not similar ClockType::time_point");

    return true;
}

template <typename T>
constexpr bool fulfills_member_requirements() {
    static_assert(std::is_default_constructible<T>::value, "T is not default constructible");
    static_assert(std::is_copy_constructible<T>::value, "T is not copy constructible");
    static_assert(std::is_copy_assignable<T>::value, "T is not copy assignable");
    static_assert(std::is_destructible<T>::value, "T is not destructible");
    static_assert(ara::core::internal::is_swappable<T>::value(), "T is not swappable");

    static_assert(is_equality_comparable<T>(), "T is not equality comparable");
    static_assert(is_lessthan_comparable<T>(), "T is not lessthan comparable");
    static_assert(fulfills_numeric_type_requirements<T>(), "T is not fulfilling numeric type requirement");

    return true;
}

template <typename T>
bool fulfills_trivial_clock_requirements() {
    // See https://en.cppreference.com/w/cpp/named_req/TrivialClock
    // T satisfies the Clock requirements
    static_assert(fulfills_clock_requirements<T>(),  "T is not fulfilling clock requirements");
    // - the types T::rep, T::duration, and T::time_point satisfy the requirements of EqualityCom-
    //   parable, LessThanComparable, DefaultConstructible, CopyCon-
    //   structible, CopyAssignable, Destructible
    // - lvalues of the types T::rep, T::duration, and T::time_point are swappable
    static_assert(fulfills_member_requirements<typename T::rep>(), "T::rep is not fulfilling member requirements");
    static_assert(fulfills_member_requirements<typename T::duration>(), "T::duration is not fulfilling member requirements");
    static_assert(fulfills_member_requirements<typename T::time_point>(), "T::time_point is not fulfilling member requirements");
    static_assert(ara::core::SteadyClock::is_steady==true, "ara::core::SteadyClock::is_steady is false");
    // the function T::now() does not throw exceptions
    static_assert(noexcept(T::now()), "T::now() is not noexcept(true)");
    // the type T::time_point::clock fulfills the TrivialClock requirements, recursively.
    static_assert(std::is_same<T, typename T::time_point::clock>::value ||
                  fulfills_trivial_clock_requirements<typename T::time_point::clock>(),"T::time_point::clock is not fulfilling the TrivialClock requirements, recursively.");
    return true;
}


namespace core_steadyclock_ut {
/// @brief Unit/Component/Binary Tests of SteadyClock class
///
/// @page SteadyClockUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SteadyClockTest
///     :id: TS_UT_TS_CT_TS_BT_STEADYCLOCK
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_STEADYCLOCK
///     :tests: SWS_CORE_06401, SWS_CORE_06431, SWS_CORE_06412, SWS_CORE_06413, SWS_CORE_06411, SWS_CORE_06414, SWS_CORE_06432,
///             SWS_CORE_11800, SWS_CORE_11801, SC_ARA_CORE_UTILITY, SB_CORETYPES, PUB_CORE_STEADYCLOCK_INTERFACE
///     :tags: test_req_based, test_interface
///
///      **Test Goal:**
///
///          Verify the behaviour of the SteadyClock data-type implementation. All members and methods of the class are tested.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: SteadyClockUnitComponentBinaryTestsCases
///            :project: ara-core
///
/// @endverbatim
/// @}

/// @page SteadyClockUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the SteadyClock class ``is_steady`` member is always true, indicating monotonicity.
///
/// **Members under Test:**
///
/// .. doxygenclass:: ara::core::SteadyClock
///   :project: ara-core
///   :members: is_steady
///   :outline:
///
/// **Test Method:**
///
/// .. doxygenfunction:: core_steadyclock_ut::TEST(SteadyClockTest, SteadyClock_IsSteady_Success)
///   :project: ara-core
///
/// **Test Strategy:** This is a Requirements-based test for :need:`SWS_CORE_06431`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a boolean constant variable and assign       | A boolean variable is created and assigned |
/// |          | ara::core::SteadyClock::is_steady to it.            | The value of isSteady is equals to true.   |
/// |          | Check for the value of isSteady.                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SteadyClockTest, SteadyClock_IsSteady_Success) {
    constexpr bool isSteady = ara::core::SteadyClock::is_steady;
    EXPECT_TRUE(isSteady);
}

/// @page SteadyClockUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the number of ticks in the clock’s duration is represented by a signed integer that is 64 bits wide.
///
/// **Members under Test:**
///
/// .. doxygenclass:: ara::core::SteadyClock
///   :project: ara-core
///   :members: rep
///   :outline:
///
/// **Test Method:**
///
/// .. doxygenfunction:: core_steadyclock_ut::TEST(SteadyClockTest, SteadyClock_RepTypeSize_Success)
///   :project: ara-core
///
/// **Test Strategy:** This is a Requirements-based test for :need:`SWS_CORE_06412`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check the size of ara::core::SteadyClock::rep using | The size of ara::core::SteadyClock::rep is |
/// |          | std::is_same.                                       | equal to signed integer of 64 bits.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SteadyClockTest, SteadyClock_RepTypeSize_Success) {
    EXPECT_EQ(true, (std::is_same<ara::core::SteadyClock::rep, std::int64_t>::value));
}

/// @page SteadyClockUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the representation of clock tick period is of type ``std::ratio<1, 1000000000>``.
///
/// **Members under Test:**
///
/// .. doxygenclass:: ara::core::SteadyClock
///   :project: ara-core
///   :members: period
///   :outline:
///
/// **Test Method:**
///
/// .. doxygenfunction:: core_steadyclock_ut::TEST(SteadyClockTest, SteadyClock_Period_Success)
///   :project: ara-core
///
/// **Test Strategy:** This is a Requirements-based test for :need:`SWS_CORE_06413`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check the type of ara::core::SteadyClock::period    | The ara::core::SteadyClock::period is of   |
/// |          | using std::is_same.                                 | type std::nano (std::ratio<1, 1000000000>).|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SteadyClockTest, SteadyClock_Period_Success) {
    EXPECT_EQ(true, (std::is_same<ara::core::SteadyClock::period, std::nano>::value));
}

/// @page SteadyClockUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the SteadyClock class Time interval representation type.
///
/// **Members under Test:**
///
/// .. doxygenclass:: ara::core::SteadyClock
///   :project: ara-core
///   :members: duration
///   :outline:
///
/// **Test Method:**
///
/// .. doxygenfunction:: core_steadyclock_ut::TEST(SteadyClockTest, SteadyClock_Duration_Success)
///   :project: ara-core
///
/// **Test Strategy:** This is a Requirements-based test for :need:`SWS_CORE_06411`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check the type of ara::core::SteadyClock::duration  | The ara::core::SteadyClock::duration is of |
/// |          | using std::is_same.                                 | type std::chrono::duration<std::int64_t,   |
/// |          |                                                     | std::nano>.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SteadyClockTest, SteadyClock_Duration_Success) {
    using rep = std::int64_t;
    using period = std::nano;
    EXPECT_EQ(true, (std::is_same<ara::core::SteadyClock::duration, std::chrono::duration<rep, period>>::value));
}

/// @page SteadyClockUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the representation of a SteadyClock class time point is derived from ``std::chrono::time_point``.
///
/// **Members under Test:**
///
/// .. doxygenclass:: ara::core::SteadyClock
///   :project: ara-core
///   :members: time_point
///   :outline:
///
/// **Test Method:**
///
/// .. doxygenfunction:: core_steadyclock_ut::TEST(SteadyClockTest, SteadyClock_TimePoint_Success)
///   :project: ara-core
///
/// **Test Strategy:** This is a Requirements-based test for :need:`SWS_CORE_06414`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check the type of ara::core::SteadyClock::time_point| The ara::core::SteadyClock::time_point is  |
/// |          | using std::is_same.                                 | of type std::chrono::time_point<ara::core::|
/// |          |                                                     | SteadyClock, std::chrono::duration<        |
/// |          |                                                     | std::int64_t, std::nano>.                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SteadyClockTest, SteadyClock_TimePoint_Success) {
    using duration = std::chrono::duration<std::int64_t, std::nano>;
    EXPECT_EQ(true, (std::is_same<ara::core::SteadyClock::time_point,
                                  std::chrono::time_point<ara::core::SteadyClock, duration>>::value));
}

/// @page SteadyClockUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a time point representing the current time instant is returned using the ``now()`` API, and compare it to the return value from ``std::chrono::steady_clock::now()`` to prove they have the same epoch.
///
/// **Methods under Test:**
///
/// .. doxygenfunction:: ara::core::SteadyClock::now() noexcept
///   :project: ara-core
///   :outline:
///
/// **Test Method:**
///
/// .. doxygenfunction:: core_steadyclock_ut::TEST(SteadyClockTest, SteadyClock_CurrentTime_Success)
///   :project: ara-core
///
/// **Test Strategy:** This is a Requirements-based test for :need:`SWS_CORE_06432` and :need:`SWS_CORE_11801`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Compare the time_since_epoch from core's SteadyClock| The difference between core's SteadyClock  |
/// |          | & std chrono's steady_clock.                        | & std chrono's steady_clock is less than   |
/// |          | Check if the difference between both the time is    | 100ms.                                     |
/// |          | less than 100ms.                                    |                                            |
/// |          | The epoch for system_clock is the UNIX time start   |                                            |
/// |          | date i.e Jan 1 1970 00:00:00. steady_clock is like a|                                            |
/// |          | stopwatch, it measures time elapsed since an event, |                                            |
/// |          | in our case, the system startup.                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(SteadyClockTest, SteadyClock_CurrentTime_Success) {
    auto const std_time =
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch());
    auto const core_time =
        std::chrono::duration_cast<std::chrono::milliseconds>(ara::core::SteadyClock::now().time_since_epoch());

    auto const now_delta = core_time - std_time;
    constexpr std::chrono::milliseconds::rep eps = 100;

    EXPECT_LT(now_delta.count(), eps);
}

/// @page SteadyClockUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Cases:** Verify that SteadyClock fulfills the named requirements for ``TrivialClock``.
///
/// **Test Method:**
///
/// .. doxygenfunction:: core_steadyclock_ut::TEST(SteadyClockTest, SteadyClock_fulfills_TrivialClock)
///   :project: ara-core
///
/// **Test Strategy:** This is Requirements based test for :need:`SWS_CORE_11800`.
///
/// ========= ================================================================== ==============================
/// Test Step Description                                                        Expected Result
/// ========= ================================================================== ==============================
///     1     Satisfy the requirements of Clock which consists of rep, duration, Requirements of Clock are
///           time_point & method now(). Requirements for Clock are as follows:  fulfilled.
///           "T::rep must be an arithmetic type", "T::period is specialization
///           of std::ratio", "T::duration is duration< T::rep, T::period >",
///           "T::time_point is std::chrono::time_point<>", "T::is_steady()
///           returns const bool" & "T::now() returns T::time_point".
///     2     Satisfy requirements of TrivialClock which consistsof TC::rep,     Requirements of TrivialClock
///           TC::duration and TC::time_point. Requirements of TrivialClock are  are fulfilled.
///           as follows: "Requirements of Clock must be satisfied", "TC::rep,
///           TC::duration, and TC::time_point must satisfy requirements of
///           EqualityComparable, LessThanComparable, DefaultConstructible, Copy
///           Constructible, CopyAssignable, Destructible & NumericType" and
///           "lvalues of TC::rep, TC::duration & TC::time_point are Swappable".
///     3     Satisfy the requirements of SteadyClock by satisfying the          Requirements of SteadyClock
///           requirements of TrivialClock.                                      are fulfilled.
/// ========= ================================================================== ==============================
///
/// @endverbatim
/// @}

TEST(SteadyClockTest, SteadyClock_fulfills_TrivialClock) {
    EXPECT_TRUE(fulfills_trivial_clock_requirements<ara::core::SteadyClock>());
}

} // namespace core_steadyclock_ut
