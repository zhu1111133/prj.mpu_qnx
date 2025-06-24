//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/include/bosch/vrte/stm/timeouttypes.hpp
/// @brief     Timeout types header for "CtimeoutCallback" and "CTimeoutHandle".
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_TIMEOUTTYPES_HPP_INCLUDED
#define BOSCH_VRTE_STM_TIMEOUTTYPES_HPP_INCLUDED

#include "ara/core/steady_clock.h"

#include "bosch/vrte/stm/types.hpp"
#include <functional>

namespace bosch
{
namespace vrte
{
namespace stm
{

struct CTimeoutCallback final
{
    /// @brief Constructor
    ///
    /// @param f_name Name of the timeout.
    /// @param f_callback Callback function.
    /// @param f_doLogging Flag to control to print DLT logs at the start, abort or expiration of the timer.
    CTimeoutCallback(const String& f_name, const std::function<void()>& f_callback, bool f_doLogging = false);
    /// @brief Get name of callback.
    const String& getName() const;
    /// @brief Get callback function pointer.
    std::function<void()> getCallBack() const;
    /// @brief Get flag for logging is enabled.
    bool doLogging() const;

    /// @brief Name of callback.
    String m_name;
    /// @brief Callback function pointer.
    std::function<void()> m_callback;
    /// @brief Flag for logging is enabled.
    bool m_doLogging;
};

struct CTimeoutHandle final
{
    /// @brief Constructor
    ///
    /// @param f_timeout Timeout in millisecond.
    ///  this values will be added to the current time to get the absolute time point.
    explicit CTimeoutHandle(const std::chrono::milliseconds f_timeout);
    /// @brief Default constructor
    CTimeoutHandle();

    /// @brief compare function.
    /// compares this object with the object "f_handle"
    ///
    /// @param f_handle Handle to compare with.
    /// @return : -1 -> object is lower then "f_handle"
    ///           +1 -> object is greater then "f_handle"
    ///            0 -> object is equal to "f_handle"
    int cmp(const CTimeoutHandle& f_handle) const;
    ///  @brief Return the absolute time point.
    ara::core::SteadyClock::time_point getAbsTimePoint() const;

    ///  @brief Absolute time point.
    ara::core::SteadyClock::time_point m_absTimepoint;
    ///  @brief Unique key.
    ///  This is used to get different handles that were created from
    ///  different instances distinguishable.
    uint32_t m_unique_key;
};

/// @brief operator "==" for CTimeoutHandle.
inline bool operator==(const CTimeoutHandle& lhs, const CTimeoutHandle& rhs)
{
    return lhs.cmp(rhs) == 0;
}

/// @brief operator "!=" for CTimeoutHandle.
inline bool operator!=(const CTimeoutHandle& lhs, const CTimeoutHandle& rhs)
{
    return lhs.cmp(rhs) != 0;
}

/// @brief operator "<" for CTimeoutHandle.
inline bool operator<(const CTimeoutHandle& lhs, const CTimeoutHandle& rhs)
{
    return lhs.cmp(rhs) < 0;
}

/// @brief operator ">" for CTimeoutHandle.
inline bool operator>(const CTimeoutHandle& lhs, const CTimeoutHandle& rhs)
{
    return lhs.cmp(rhs) > 0;
}

/// @brief operator "<=" for CTimeoutHandle.
inline bool operator<=(const CTimeoutHandle& lhs, const CTimeoutHandle& rhs)
{
    return lhs.cmp(rhs) <= 0;
}

/// @brief operator ">=" for CTimeoutHandle.
inline bool operator>=(const CTimeoutHandle& lhs, const CTimeoutHandle& rhs)
{
    return lhs.cmp(rhs) >= 0;
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_TIMEOUTTYPES_HPP_INCLUDED
