//=============================================================================
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/fun/time/ucm/lib/fun/time.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN__TIME_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN__TIME_H_

#include <ctime>
#include <limits>
#include <cerrno>
#include <type_traits>

#include "ucm/mock/sequence.h"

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

inline bool clock_addns(struct timespec* ts, long) noexcept
{
    ts->tv_sec  = ucm::mock::Sequence::pop<decltype(ts->tv_sec)>();
    ts->tv_nsec = ucm::mock::Sequence::pop<decltype(ts->tv_nsec)>();
    return ucm::mock::Sequence::pop<bool>();
}

inline bool clock_addus(struct timespec* ts, long) noexcept
{
    ts->tv_sec  = ucm::mock::Sequence::pop<decltype(ts->tv_sec)>();
    ts->tv_nsec = ucm::mock::Sequence::pop<decltype(ts->tv_nsec)>();
    return ucm::mock::Sequence::pop<bool>();
}

inline bool clock_addms(struct timespec* ts, long) noexcept
{
    ts->tv_sec  = ucm::mock::Sequence::pop<decltype(ts->tv_sec)>();
    ts->tv_nsec = ucm::mock::Sequence::pop<decltype(ts->tv_nsec)>();
    return ucm::mock::Sequence::pop<bool>();
}

inline struct tm* gmtime_r(const time_t*, struct tm*) noexcept
{
    return ucm::mock::Sequence::pop<struct tm*>();
}

}  // namespace fun
}  // namespace lib

inline bool operator<(const struct timespec&, const struct timespec&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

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

inline bool operator==(const struct timespec&, const struct timespec&) noexcept
{
    return ucm::mock::Sequence::pop<bool>();
}

inline bool
operator!=(const struct timespec& lhs, const struct timespec& rhs) noexcept
{
    return !(lhs == rhs);
}

}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCM_AAP_LIBRARY__UCM_LIB_FUN__TIME_H_ */
