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
/// @file      libs/common/include/bosch/vrte/stm/timeout.hpp
/// @brief     Timeout class header.
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_TIMEOUT_HPP_INCLUDED
#define BOSCH_VRTE_STM_TIMEOUT_HPP_INCLUDED

#include <chrono>

#include "bosch/vrte/stm/timeouttypes.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

/// @brief Generic timeout handling.
///
/// Use this class in order to start abortable timeouts.
class CTimeout
{
public:
    /// @brief Constructor
    ///
    /// @param f_name Name of the timeout.
    /// @param f_doLogging Flag to control to print DLT logs at the start, abort or expiration of the timer.
    CTimeout(const String& f_name, bool f_doLogging = true);

    /// @brief Destructor
    ~CTimeout();
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTimeout);

    /// @brief Start timeout.
    ///
    /// @param f_timeout    Timeout interval.
    /// @param f_callback   Callback to be called in case of a timeout.
    /// @return             false if the timeout could not be started.
    bool start(const std::chrono::milliseconds& f_timeout, const std::function<void()>& f_callback);

    /// @brief Abort timeout.
    ///
    /// When a timeout thread is aborted the callback will not be called.
    void abort();

    /// @brief  Return running state of timeout.
    ///
    /// @return true if timeout thread is currently running.
    bool isRunning() const;

private:
    // Flag indicating that the timeout thread shall be aborted.
    // Is used together with m_mutex and m_condition-
    bool m_aborted;

    // Flag to decide to log the start, the abort and the expiration of timers
    bool m_doLogging;

    CTimeoutHandle m_timeoutHandle;

    String m_name;
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_TIMEOUT_HPP_INCLUDED
