//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/time.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__TIME_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__TIME_H_

#include <ctime>
#include <limits>
#include <cerrno>
#include <type_traits>

/// @addtogroup bosch_vrte_ucm_lib_fun
/// @{

#define MS_PER_S 1000L
#define US_PER_S (MS_PER_S * 1000L)
#define NS_PER_S (US_PER_S * 1000L)
#define NS_PER_US 1000L
#define NS_PER_MS (NS_PER_US * 1000L)

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

/// @brief Add nanoseconds to timespec.
/// @return true if success
/// @return false if overflow
bool clock_addns(struct timespec* ts, long nsec) noexcept;

/// @brief Add microseconds to timespec.
/// @return true if success
/// @return false if overflow
bool clock_addus(struct timespec* ts, long usec) noexcept;

/// @brief Add milliseconds to timespec.
/// @return true if success
/// @return false if overflow
bool clock_addms(struct timespec* ts, long msec) noexcept;

/// @brief Wrapper around gmtime_r
struct tm *gmtime_r(const time_t *timep, struct tm *result) noexcept;

}  // namespace fun
}  // namespace lib

bool operator<(const struct timespec& lhs, const struct timespec& rhs) noexcept;

inline bool
operator>(const struct timespec& lhs, const struct timespec& rhs) noexcept
{
    return rhs < lhs;
}

inline bool
operator<=(const struct timespec& lhs, const struct timespec& rhs) noexcept
{
    return !(lhs > rhs);
}

inline bool
operator>=(const struct timespec& lhs, const struct timespec& rhs) noexcept
{
    return !(lhs < rhs);
}

inline bool
operator==(const struct timespec& lhs, const struct timespec& rhs) noexcept
{
    return (lhs.tv_sec == rhs.tv_sec) and (lhs.tv_nsec == rhs.tv_nsec);
}

inline bool
operator!=(const struct timespec& lhs, const struct timespec& rhs) noexcept
{
    return !(lhs == rhs);
}

/// @brief Wrapper around gmtime_r
struct tm *gmtime_r(const time_t *timep, struct tm *result);


}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif /* UCM_AAP_LIBRARY__UCM_LIB_FUN__TIME_H_ */
