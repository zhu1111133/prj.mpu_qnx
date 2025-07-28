//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BOSCH_VRTE_LOG_INTERNAL_HELPERS_H_
#define BOSCH_VRTE_LOG_INTERNAL_HELPERS_H_

#include <ara/core/string.h>
#include <ara/core/string_view.h>

#include <ratio>
#include <string>
#include <type_traits>

namespace ara {
namespace log {
namespace internal {

/**
 * @defgroup helpers Helper functions and enums
 * @brief Implementation details used by ara::log.
 */

/// @addtogroup helpers
/// @{

/**
 * @brief Flatcfg log levels, in decreasing order of severity
 * 
 * Need to be in sync with the Log.ecucfgdsl levels
 */
enum class FlatcfgLogLevel : std::int32_t {
    LOGCFG_LOG_DEFAULT = -1,
    LOGCFG_LOG_OFF = 0x00,
    LOGCFG_LOG_FATAL = 0x01,
    LOGCFG_LOG_ERROR = 0x02,
    LOGCFG_LOG_WARN = 0x03,
    LOGCFG_LOG_INFO = 0x04,
    LOGCFG_LOG_DEBUG = 0x05,
    LOGCFG_LOG_VERBOSE = 0x06
};

/**
 * @brief LogReturn. Flags to define return values.
 * @note This is required to hide include/implementation of dlt on exported headers
 *
 * Maps one-by-one to the values from DltReturnValue.
 * @sa <dlt/dlt_types.h>
 */
enum class LogReturnValue : std::int8_t {
    kReturnLoggingDisabled = -7,
    kReturnUserBufferFull = -6,
    kReturnWrongParameter = -5,
    kReturnBufferFull = -4,
    kReturnPipeFull = -3,
    kReturnPipeError = -2,
    kReturnError = -1,
    kReturnOk = 0,
    kReturnTrue = 1
};

/**
 * @brief Units of time in SI notation for a given ratio (period).
 * @note available units are:
 *  ns (nano second)
 *  us (micro second)
 *  ms (milli second)
 *  cs (centi second)
 *  ds (deci second)
 *  s (second)
 *  min (minute)
 *  h (hour)
 *  d (day)
 *  weeks : there is no standard symbol for week
 *  mo (month) : there is no standard symbol for month
 *  a (year)
 */

template <typename Period, typename std::enable_if<std::is_same<Period, std::nano>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "ns";
}

template <typename Period, typename std::enable_if<std::is_same<Period, std::micro>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "us";
}

template <typename Period, typename std::enable_if<std::is_same<Period, std::milli>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "ms";
}

template <typename Period, typename std::enable_if<std::is_same<Period, std::centi>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "cs";
}

template <typename Period, typename std::enable_if<std::is_same<Period, std::deci>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "ds";
}

template <typename Period, typename std::enable_if<std::is_same<Period, std::ratio<1>>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "s";
}

template <typename Period, typename std::enable_if<std::is_same<Period, std::ratio<60>>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "min";
}
template <typename Period, typename std::enable_if<std::is_same<Period, std::ratio<3600>>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "h";
}
template <typename Period, typename std::enable_if<std::is_same<Period, std::ratio<86400>>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "d";
}

template <typename Period, typename std::enable_if<std::is_same<Period, std::ratio<604800>>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "weeks";
}

template <typename Period, typename std::enable_if<std::is_same<Period, std::ratio<2629746>>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "mo";
}

template <typename Period, typename std::enable_if<std::is_same<Period, std::ratio<31556952>>::value>::type* = nullptr>
constexpr ara::core::StringView duration_si_unit() {
    return "a";
}

} // namespace internal
} // namespace log
} // namespace ara
#endif // BOSCH_VRTE_LOG_INTERNAL_HELPERS_H_
