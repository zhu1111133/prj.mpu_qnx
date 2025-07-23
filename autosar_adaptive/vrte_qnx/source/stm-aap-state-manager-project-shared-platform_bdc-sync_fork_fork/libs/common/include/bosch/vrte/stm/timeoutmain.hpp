//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/include/bosch/vrte/stm/timeoutmain.hpp
/// @brief     Timeout mainthread class header.
/// @copyright Robert Bosch GmbH 2023-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_TIMEOUTMAIN_HPP_INCLUDED
#define BOSCH_VRTE_STM_TIMEOUTMAIN_HPP_INCLUDED

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <typeinfo>

#include "bosch/vrte/stm/thread.hpp"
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
class CTimeoutMain
{
public:
    /// @brief Constructor
    ///
    /// @param f_ref       Reference for thread configuration.
    /// @param f_name      Thread name.
    /// @param f_doLogging Flag to control to print DLT logs at the start, abort or expiration of the timer.
    CTimeoutMain(const String& f_ref, const String& f_name, bool f_doLogging = false);

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTimeoutMain);

    /// @brief init
    /// has to be called once at startup
    ///
    /// @param f_ref       Reference for thread configuration.
    /// @param f_name      Thread name.
    /// @param f_doLogging Flag to control to print DLT logs at the start, abort or expiration of the timer.
    static void init(const String& f_ref, const String& f_name, bool f_doLogging = false);
    /// @brief finish
    /// has to be called once at the end of a process
    ///
    static void finish();
    /// @brief getSingleton
    /// Get global "CTimeoutMain" instance.
    ///
    /// @return shared pointer to singleton
    static std::shared_ptr<CTimeoutMain> getSingleton();

    /// @brief Start timeout.
    ///
    /// @param f_timeout    Timeout interval.
    /// @param f_callback   Callback to be called in case of a timeout.
    /// @return             handle that can be used to abort the timeout.
    CTimeoutHandle start(const std::chrono::milliseconds& f_timeout, const CTimeoutCallback& f_callback);
    /// @brief Abort timeout.
    ///
    /// @param f_timeoutHandle    Timeout handle that was returned from "start".
    void abort(const CTimeoutHandle& f_timeoutHandle);
    /// @brief Get unique Key.
    ///
    /// @return    An integer that is counted up permanentally.
    ///            This is used to get timeouts with the same time distinguishable.
    uint32_t getUniqueKey();

private:
    /// @brief Internal timeout thread.
    ///
    void thread();
    /// @brief Internal shutdown function.
    ///
    void shutdown();
    /// @brief Internal function to wait for notifications.
    /// This must be done if a timeout is added or removed
    ///
    void waitForNotify();
    /// @brief schedule callbacks.
    /// All timouts callbacks with a time lower or equal the current time are called
    /// and erase from the table
    ///
    void scheduleCallbacks();

    /// @brief flag that the thread will be terminated.
    static bool m_aborted;
    /// @brief flag that the thread itself creates debugging logs.
    bool m_doLogging;

    /// @brief name of the thread.
    String m_name{};
    /// @brief thread class.
    CThread m_thread;
    /// @brief conditional variable that is used in "waitForNotify".
    std::condition_variable m_condition{};
    /// @brief mutex to lock access to "m_timeoutTable"
    std::mutex m_mutex{};

    /// @brief holds the sorted table of timeoput callbacks.
    Map<CTimeoutHandle, CTimeoutCallback> m_timeoutTable;
    /// @brief unique key that will be used by "getUniqueKey".
    std::atomic<uint32_t> m_uniqueKey;
    /// @brief shared pointer to singleton instance.
    static std::shared_ptr<CTimeoutMain> g_CTimeoutMain;
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_TIMEOUTMAIN_HPP_INCLUDED
