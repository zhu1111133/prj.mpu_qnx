// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
/// @copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file timestamp.h
/// @brief timestamp type using TimeBase class as template
//==============================================================================

#include <chrono>
#include <cstdint>

#ifndef ARA_TSYNC_TIMESTAMP_H_
#define ARA_TSYNC_TIMESTAMP_H_

namespace ara {
namespace tsync {

/// @brief The class TimeBase is a pseudo-clock
///
/// The class TimeBase is a pseudo-clock that is used as the first template argument to std::chrono::time_point to
/// indicate that the time point represents local time with respect of a not-yet-specified timeBaseResource.
/// @traceid{SWS_TS_01260}
struct TimeBase {
    /// @brief required type declaration to fullfill the C++ Clock requirements representing the number of ticks
    ///
    /// @traceid{SWS_TS_01261}
    using rep = std::int64_t;
    /// @brief required type declaration to fullfill the C++ Clock requirements representing the tick period of the
    /// duration
    ///
    /// @traceid{SWS_TS_01262}
    using period = std::nano;
    /// @brief required type declaration to fullfill the C++ Clock requirements used to measure the time since epoch
    ///
    /// @traceid{SWS_TS_01263}
    using duration = std::chrono::duration<rep, period>;
    /// @brief represents a point in time
    ///
    /// @traceid{SWS_TS_01264}
    using time_point = std::chrono::time_point<TimeBase>;
    /// @brief required constant to fullfill the C++ Clock requirements as steady clock
    ///
    /// @traceid{SWS_TS_01265}
    constexpr static bool is_steady = false;
};

/// @brief Standard timestamp type as alias of a generic time_point
/// @traceid{SWS_TS_01251}
using Timestamp = std::chrono::time_point<TimeBase, std::chrono::nanoseconds>;

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_TIMESTAMP_H_
