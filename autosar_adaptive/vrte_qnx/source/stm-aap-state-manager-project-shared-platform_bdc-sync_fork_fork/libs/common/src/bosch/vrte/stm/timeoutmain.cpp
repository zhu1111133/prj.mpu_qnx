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
/// @file      libs/common/src/bosch/vrte/stm/timeoutmain.cpp
/// @brief     Timeout mainthread implementation.
/// @copyright Robert Bosch GmbH 2023-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/timeoutmain.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

/* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization,
    "Static object dynamic initialization, analyzed by PWI #35645", true); */
std::shared_ptr<CTimeoutMain> CTimeoutMain::g_CTimeoutMain{nullptr};
bool                          CTimeoutMain::m_aborted{false};

CTimeoutMain::CTimeoutMain(const String& f_ref, const String& f_name, bool f_doLogging)
    : m_doLogging(f_doLogging)
    , m_name(f_name)
    , m_thread(f_ref, f_name, f_doLogging)
    , m_timeoutTable()
    , m_uniqueKey(0U)
{
    if (m_thread.start([this]() { thread(); }))
    {
        if (f_doLogging)
        {
            LOG_DEBUG() << "timeout main thread " << quote(f_name) << " started.";
        }
    }
    else
    {
        LOG_ERROR() << "cannot start timeout main thread " << quote(f_name) << ".";
    }
}

CTimeoutHandle CTimeoutMain::start(const std::chrono::milliseconds& f_timeout, const CTimeoutCallback& f_callback)
{
    auto handle{CTimeoutHandle{f_timeout}};
    {
        std::lock_guard<std::mutex> guard{m_mutex};
        m_timeoutTable.insert(std::pair<CTimeoutHandle, CTimeoutCallback>(handle, f_callback));
    }
    m_condition.notify_one();
    return handle;
}

void CTimeoutMain::abort(const CTimeoutHandle& f_timeoutHandle)
{
    bool result{false};
    {
        std::lock_guard<std::mutex> guard{m_mutex};
        result = 0U != m_timeoutTable.erase(f_timeoutHandle);
    }
    if (result)
    {
        m_condition.notify_one();
    }
}

void CTimeoutMain::waitForNotify()
{
    bool                               hasTimeout{false};
    std::unique_lock<std::mutex>       guard{m_mutex};
    ara::core::SteadyClock::time_point absTimeOut{};
    {
        auto it{m_timeoutTable.begin()};
        if (it != m_timeoutTable.end())
        {
            hasTimeout = true;
            absTimeOut = it->first.getAbsTimePoint();
        }
    }
    if (hasTimeout)
    {
        m_condition.wait_until(guard, absTimeOut);
    }
    else
    {
        m_condition.wait(guard);
    }
}

void CTimeoutMain::scheduleCallbacks()
{
    Vector<std::function<void()>> callbacks{};
    for (;;)
    {
        std::lock_guard<std::mutex> guard{m_mutex};
        auto                        it{m_timeoutTable.begin()};
        if (it == m_timeoutTable.end())
        {
            break;
        }
        if (it->first.getAbsTimePoint() <= ara::core::SteadyClock::now())
        {
            auto cb{it->second.getCallBack()};
            if (!cb)
            {
                LOG_ERROR() << "No callback provided to timeout thread (name: " << quote(it->second.getName()) << ").";
            }
            else
            {
                if (it->second.doLogging())
                {
                    LOG_DEBUG() << "Timeout thread timed out (name: " << quote(it->second.getName()) << ").";
                }
                callbacks.push_back(cb);
            }
            m_timeoutTable.erase(it);
        }
        else
        {
            break;
        }
    }
    // call callbacks out of locked area
    for (auto cb : callbacks)
    {
        cb();
    }
}

void CTimeoutMain::thread()
{
    while (!m_aborted)
    {
        waitForNotify();
        if (!m_aborted)
        {
            scheduleCallbacks();
        }
    }
}

void CTimeoutMain::init(const String& f_ref, const String& f_name, bool f_doLogging)
{
    g_CTimeoutMain = std::make_shared<CTimeoutMain>(f_ref, f_name, f_doLogging);
}

void CTimeoutMain::finish()
{
    auto timeoutmain{CTimeoutMain::g_CTimeoutMain};
    CTimeoutMain::g_CTimeoutMain.reset();
    if (timeoutmain)
    {
        timeoutmain->shutdown();
    }
    else
    {
        LOG_ERROR() << "timeout main thread not started .";
    }
}

void CTimeoutMain::shutdown()
{
    m_aborted = true;
    m_condition.notify_one();
    m_thread.join();
    if (m_doLogging)
    {
        LOG_DEBUG() << "timeout main thread terminated.";
    }
}

uint32_t CTimeoutMain::getUniqueKey()
{
    return m_uniqueKey++;
}

std::shared_ptr<CTimeoutMain> CTimeoutMain::getSingleton()
{
    return g_CTimeoutMain;
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
