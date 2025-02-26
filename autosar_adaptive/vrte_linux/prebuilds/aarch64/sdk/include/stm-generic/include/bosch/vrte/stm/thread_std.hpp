//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/include/bosch/vrte/stm/thread_std.hpp
/// @brief     CThread class as facade for std::thread
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_THREAD_STD_HPP_INCLUDED
#define BOSCH_VRTE_STM_THREAD_STD_HPP_INCLUDED

#include "bosch/vrte/stm/logging.hpp"

#include <string>
#include <thread>

namespace bosch
{
namespace vrte
{
namespace stm
{

/// @brief Facade for the std::thread class.
class CThread
{
public:
    /// @brief Constructor
    /// @param f_ref       Reference for thread configuration.
    /// @param f_name      Thread name.
    /// @param f_doLogging Flag to control to print DLT logs at the start, abort or expiration of the timer.
    CThread(const std::string& f_ref, const std::string& f_name, bool f_doLogging = true)
        : m_ref(f_ref)
        , m_name(f_name)
        , m_doLogging(f_doLogging)
    {
    }

    /// @brief Destructor
    /// Will join a running thread.
    ~CThread()
    {
        join();
    }

    /// @brief Start thread.
    /// @param f_fnc    Thread function.
    /// @param f_args   Thread function arguments.
    /// @return         true if thread started successfully.
    template <typename Function, typename... Args> bool start(Function&& f_fnc, Args&&... f_args);

    /// @brief Check if thread is running.
    /// @return         true if thread is running.
    bool isRunning() const
    {
        return m_thread.joinable();
    }

    /// @brief Join thread.
    void join();

protected:
    std::string m_ref;
    std::string m_name;
    bool        m_doLogging;
    std::thread m_thread;
};

template <typename Function, typename... Args> inline bool CThread::start(Function&& f_fnc, Args&&... f_args)
{
    if (m_doLogging)
    {
        CLogger(CLogger::LogLevel::Verbose, CLogger::Context::ALL, __FILE__, __LINE__, __func__).getStream()
            << "Start thread name " << quote(m_name) << " by std::thread";
    }
    m_thread = std::thread(std::forward<Function&&>(f_fnc), std::forward<Args&&>(f_args)...);
    pthread_setname_np(m_thread.native_handle(), m_name.c_str());
    return true;
}

inline void CThread::join()
{
    if (m_thread.joinable())
    {
        m_thread.join();
    }
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // #ifndef BOSCH_VRTE_STM_THREAD_STD_HPP_INCLUDED
