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

/// @file steady_clock.h
/// @brief A class representing an AUTOSAR Steady Clock, this clock is most suitable for measuring intervals.
//===========================================================================================================

#ifndef ARA_CORE_STEADY_CLOCK_H_
#define ARA_CORE_STEADY_CLOCK_H_

#include <chrono>
#include <cstdint>

namespace ara {
namespace core {

/// @brief This clock represents a monotonic clock.
///
/// @attention Time points of this clock cannot decrease as physical time moves
///            forward and the time between ticks of this clock is constant.
///
/// @traceid{SWS_CORE_06401}
/// @traceid{SWS_CORE_11800}
class SteadyClock final {
   public:
    /// @brief An arithmetic type representing the number of ticks in the clock’s duration.
    ///
    /// @traceid{SWS_CORE_06412}
    using rep = std::int64_t;

    /// @brief A std::ratio type representing the tick period of the clock, in seconds.
    ///
    /// @traceid{SWS_CORE_06413}
    using period = std::nano;

    /// @brief Represents a time interval, consisting of a count of ticks of type Rep and a tick period.
    ///
    /// @traceid{SWS_CORE_06411}
    using duration = std::chrono::duration<rep, period>;

    /// @brief Represents represents a point in time. Stores a value of type duration indicating
    /// the time interval from the start of the Clock's epoch.
    ///
    /// @traceid{SWS_CORE_06414}
    using time_point = std::chrono::time_point<SteadyClock, duration>;

    /// @brief public static member constant, represents a flag denoting whether
    /// this type represents a steady clock. It's value is always true.
    ///
    /// @traceid{SWS_CORE_06431}
    // RULECHECKER_comment(2, 1, check_single_use_pod_variable, "This data-member is provided as specified by the AUTOSAR Adaptive Standard", true)
    // coverity[autosar_cpp14_a0_1_1_violation] This data-member is provided as specified by the AUTOSAR Adaptive Standard.
    static constexpr bool is_steady{true};

    /// @brief Returns a time_point representing the current value of the clock.
    /// @traceid{SWS_CORE_06432}
    static time_point now() noexcept {
        duration dur{std::chrono::steady_clock::now().time_since_epoch()};
        time_point tp{dur};
        return tp;
    }
};

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_STEADY_CLOCK_H_
