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
/// @file      libs/common/src/bosch/vrte/stm/timeoutthread.cpp
/// @brief     Timeout thread class header implementation.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/timeoutthread.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

CTimeoutThread::CTimeoutThread(const std::string& f_ref, const std::string& f_name, bool f_doLogging)
    : m_name(f_name)
    , m_thread(f_ref, f_name, f_doLogging)
    , m_stopped(false)
    , m_doLogging(f_doLogging)
{
}

CTimeoutThread::~CTimeoutThread()
{
    abort();
}

bool CTimeoutThread::start(std::chrono::milliseconds f_timeout, std::function<void()> f_callback)
{
    bool ret = true;

    // Join a previously timed out thread.
    if (m_thread.isRunning() && m_stopped)
    {
        m_thread.join();
    }

    if (!m_thread.isRunning())
    {
        m_aborted = false;
        m_stopped = false;
        ret       = m_thread.start(&CTimeoutThread::thread, this, f_timeout, f_callback);
        if (!ret)
        {
            LOG_ERROR() << "Could not start timeout thread";
        }
    }
    else
    {
        LOG_ERROR() << "Trying to start timeout thread that is already running (name: " << quote(m_name) << ").";
        ret = false;
    }

    return ret;
}

void CTimeoutThread::abort()
{
    if (!m_stopped)
    {
        m_stopped = true;

        {
            std::lock_guard<std::mutex> guard(m_mutex);
            m_aborted = true;
        }

        m_condition.notify_one();
        m_thread.join();
    }
}

void CTimeoutThread::thread(std::chrono::milliseconds f_timeout, std::function<void()> f_callback)
{
    if (m_doLogging)
    {
        LOG_DEBUG() << "Timeout thread started (timeout: " << f_timeout.count() << " ms, name: " << quote(m_name)
                    << ").";
    }

    std::unique_lock<std::mutex> guard(m_mutex);

    auto ret        = std::cv_status::no_timeout;
    auto absTimeOut = std::chrono::steady_clock::now() + f_timeout;

    while (!m_aborted && (std::cv_status::timeout != ret))
    {
        ret = m_condition.wait_until(guard, absTimeOut);
        // If this is a spurious wakeup, ret will be 'no_timeout'.
    }

    m_stopped = true;

    if (m_aborted)
    {
        // Thread aborted
        if (m_doLogging)
        {
            LOG_DEBUG() << "Timeout thread aborted (name: " << quote(m_name) << ").";
        }
    }
    else
    {
        // Timed out.
        if (m_doLogging)
        {
            LOG_DEBUG() << "Timeout thread timed out (name: " << quote(m_name) << ").";
        }
        if (f_callback)
        {
            f_callback();
        }
        else
        {
            LOG_ERROR() << "No callback provided to timeout thread (name: " << quote(m_name) << ").";
        }
    }
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
