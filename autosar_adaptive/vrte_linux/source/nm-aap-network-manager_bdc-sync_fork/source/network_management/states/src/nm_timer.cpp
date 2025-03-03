//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#include "nm_timer.h"

#include <NmExclusiveControlObject.h>

namespace nm
{
const uint16_t CNmTimer::m_nmTimerInvalidId = 0U;

/* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Constructor is constexpr specified.", false) */
CNmTimer s_nmTimer{};

void CNmTimer::initialize()
{
    if (!m_waitThread)
    {
        m_stopWait   = false;
        m_waitThread = std::make_shared<std::thread>([this]() { waitThread(); });
    }
    else
    {
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "timer class already initialized.";
    }
}

void CNmTimer::terminate()
{
    if (m_waitThread)
    {
        m_stopWait = true;
        m_waitConditionVar.notify_one();
        while (!m_waitThread->joinable())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        m_waitThread->join();

        m_timerId = m_nmTimerInvalidId;
        m_timerInfoMap.clear();
        m_startIdMap.clear();
        m_runningIds.clear();
        m_waitThread = nullptr;
    }
}

uint16_t CNmTimer::registerTimer(const ara::core::String& f_name,
                                 const NmTimerDuration f_interval,
                                 const std::function<void(void)>& f_callback,
                                 const bool f_isPeriodic)
{
    /* RULECHECKER_comment(3, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "registering timer { interval:" << f_interval.count()
        << ", type:" << ((f_isPeriodic) ? "periodic }" : "one-shot }");
    uint16_t timerId = m_nmTimerInvalidId;
    if ((f_interval.count() >= 0.0) && f_callback)
    {
        updateTimerId();
        timerId                 = m_timerId;
        m_timerInfoMap[timerId] = CTimerInfoStruct(f_name, f_isPeriodic, 0.0, 0.0, f_interval, f_callback);

        /* RULECHECKER_comment(1, 3, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << (f_name.empty() ? "timer registered {" : (ara::core::String("timer registered { name: ") + f_name + " ,"))
            << "id:" << timerId << "}";
    }
    else
    {
        nm::s_logManager.getLogger()->LogDebug() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "registering timer failed : invalid parameter was specified.";
    }
    return timerId;
}

bool CNmTimer::startTimer(uint16_t f_id)
{
    bool isStarted{false};
    auto itr = m_timerInfoMap.find(f_id);
    if (itr != m_timerInfoMap.end())
    {
        /* RULECHECKER_comment(1, 4, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << (itr->second.m_name.empty() ? "starting timer {"
                                           : (ara::core::String("starting timer { name: ") + itr->second.m_name + " ,"))
            << "id:" << f_id << "}";

        itr->second.m_startTime = static_cast<NmTimerDurationValue>(
            std::chrono::duration_cast<NmTimerDuration>(std::chrono::high_resolution_clock::now().time_since_epoch())
                .count());
        if ((itr->second.m_startTime + itr->second.m_interval.count()) > TIMER_MAX_EPOCH)
        {
            itr->second.m_endTime = static_cast<NmTimerDurationValue>(TIMER_MAX_EPOCH - itr->second.m_startTime);
            nm::s_logManager.getLogger()->LogDebug()
                << CLogPrefix{__func__, __FILE__, __LINE__}
                << "starting timer failed : interval exceeds maximum time { current time:" << itr->second.m_startTime
                << ", expected end time:" << (itr->second.m_startTime + itr->second.m_interval.count())
                << ", new end time:" << itr->second.m_endTime << "}";
        }
        else
        {
            itr->second.m_endTime = static_cast<NmTimerDurationValue>(itr->second.m_startTime
                                                                      + itr->second.m_interval.count());
        }
        {
            m_startIdMap[itr->second.m_endTime].emplace_back(f_id);
        }
        isStarted = true;
        (void)m_runningIds.insert(f_id);

        m_waitConditionVar.notify_one();
    }
    else
    {
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "starting timer failed : timer not registered { timer id:" << f_id << "}";
    }
    return isStarted;
}

void CNmTimer::stopTimer(uint16_t f_id)
{
    auto itr = m_timerInfoMap.find(f_id);
    if (itr != m_timerInfoMap.end())
    {
        /* RULECHECKER_comment(1, 4, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << (itr->second.m_name.empty() ? "stopping timer {"
                                           : (ara::core::String("stopping timer { name: ") + itr->second.m_name + " ,"))
            << "id:" << f_id << "}";

        auto startIteration = m_startIdMap.find(itr->second.m_endTime);
        if (startIteration != m_startIdMap.end())
        {
            auto idIteration = std::find(startIteration->second.begin(), startIteration->second.end(), f_id);
            if (idIteration != startIteration->second.end())
            {
                static_cast<void>(startIteration->second.erase(idIteration));
            }
            if (startIteration->second.size() == 0U)
            {
                startIteration = m_startIdMap.erase(startIteration);
            }
        }
        if (startIteration == m_startIdMap.end())
        {
            static_cast<void>(m_timerInfoMap.erase(f_id));
        }
        (void)m_runningIds.erase(f_id);
    }
    else
    {
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "stopping timer failed : timer not registered { timer id:" << f_id << "}";
    }
}

bool CNmTimer::restartTimer(uint16_t f_id)
{
    bool isRestarted{false};
    auto itr = m_timerInfoMap.find(f_id);
    if (itr != m_timerInfoMap.end())
    {
        /* RULECHECKER_comment(3, 3, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << (itr->second.m_name.empty()
                    ? "restarting timer {"
                    : (ara::core::String("restarting timer { name: ") + itr->second.m_name + " ,"))
            << "id:" << f_id << "}";

        auto startIteration = m_startIdMap.find(itr->second.m_endTime);
        if (startIteration != m_startIdMap.end())
        {
            auto idIteration = std::find(startIteration->second.begin(), startIteration->second.end(), f_id);
            if (idIteration != startIteration->second.end())
            {
                static_cast<void>(startIteration->second.erase(idIteration));
            }
            if (startIteration->second.size() == 0U)
            {
                startIteration = m_startIdMap.erase(startIteration);
            }
            itr->second.m_startTime = static_cast<NmTimerDurationValue>(
                std::chrono::duration_cast<NmTimerDuration>(std::chrono::high_resolution_clock::now().time_since_epoch())
                    .count());
            if ((itr->second.m_startTime + itr->second.m_interval.count()) > TIMER_MAX_EPOCH)
            {
                itr->second.m_endTime = static_cast<NmTimerDurationValue>(TIMER_MAX_EPOCH - itr->second.m_startTime);
                nm::s_logManager.getLogger()->LogDebug()
                    << CLogPrefix{__func__, __FILE__, __LINE__}
                    << "restarting timer failed : interval exceeds maximum time { current time:"
                    << itr->second.m_startTime
                    << ", expected end time:" << (itr->second.m_startTime + itr->second.m_interval.count())
                    << ", new end time:" << itr->second.m_endTime << "}";
            }
            else
            {
                itr->second.m_endTime = static_cast<NmTimerDurationValue>(itr->second.m_startTime
                                                                          + itr->second.m_interval.count());
            }
            {
                m_startIdMap[itr->second.m_endTime].emplace_back(f_id);
            }
            isRestarted = true;
            (void)m_runningIds.insert(f_id);
        }
    }
    else
    {
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__}
            << "restarting timer failed : timer not registered { timer id:" << f_id << "}";
    }
    return isRestarted;
}

bool CNmTimer::isValidId(uint16_t f_id)
{
    auto itr = m_timerInfoMap.find(f_id);
    return (itr != m_timerInfoMap.end());
}

bool CNmTimer::isRunning(uint16_t f_id) const
{
    return (m_runningIds.count(f_id) > 0U);
}

void CNmTimer::waitThread()
{
    while (!m_stopWait)
    {
        std::unique_lock<std::mutex> lock(s_timerUpdateMutex);
        m_waitConditionVar.wait(lock, [this]() -> bool { return ((m_stopWait) || (!m_startIdMap.empty())); });
        if (!m_stopWait)
        {
            while ((!m_startIdMap.empty())
                   && (std::chrono::duration_cast<NmTimerDuration>(
                           std::chrono::high_resolution_clock::now().time_since_epoch())
                           .count()
                       < (m_startIdMap.begin())->first))
            {
                if (m_stopWait)
                {
                    return;
                }
                lock.unlock();
                std::this_thread::sleep_for(std::chrono::milliseconds(SLEEP_DURATION));
                lock.lock();
            }
            if (m_startIdMap.empty())
            {
                continue;
            }
            auto iterationFirstExpiration    = m_startIdMap.begin()->first;
            auto iterationFirstExpirationIds = m_startIdMap.begin()->second;
            static_cast<void>(m_startIdMap.erase(iterationFirstExpiration));

            for (auto timerId : iterationFirstExpirationIds)
            {
                auto itr = m_timerInfoMap.find(timerId);
                if (itr != m_timerInfoMap.end())
                {
                    /* RULECHECKER_comment(3, 3, check_conditional_as_sub_expression, "since this is not sub expression", false) */
                    nm::s_logManager.getLogger()->LogDebug()
                        << CLogPrefix{__func__, __FILE__, __LINE__}
                        << (itr->second.m_name.empty()
                                ? "timer expired {"
                                : (ara::core::String("timer expired { name: ") + itr->second.m_name + " ,"))
                        << "id:" << timerId << "}";

                    if (itr->second.m_isPeriodic)
                    {
                        itr->second.m_startTime = static_cast<NmTimerDurationValue>(
                            std::chrono::duration_cast<NmTimerDuration>(
                                std::chrono::high_resolution_clock::now().time_since_epoch())
                                .count());
                        if ((itr->second.m_startTime + itr->second.m_interval.count()) > TIMER_MAX_EPOCH)
                        {
                            itr->second.m_endTime = static_cast<NmTimerDurationValue>(TIMER_MAX_EPOCH
                                                                                      - itr->second.m_startTime);
                            nm::s_logManager.getLogger()->LogDebug()
                                << CLogPrefix{__func__, __FILE__, __LINE__}
                                << "restarting timer failed : interval exceeds maximum time { current time:"
                                << itr->second.m_startTime
                                << ", expected end time:" << (itr->second.m_startTime + itr->second.m_interval.count())
                                << ", new end time:" << itr->second.m_endTime << "}";
                        }
                        else
                        {
                            itr->second.m_endTime = static_cast<NmTimerDurationValue>(itr->second.m_startTime
                                                                                      + itr->second.m_interval.count());
                        }

                        m_startIdMap[itr->second.m_endTime].emplace_back(timerId);
                        itr->second.m_callback();
                    }
                    else
                    {
                        itr->second.m_callback();
                        static_cast<void>(m_timerInfoMap.erase(timerId));
                        (void)m_runningIds.erase(timerId);
                    }
                }
            }
        }
    }
}

void CNmTimer::updateTimerId()
{
    do
    {
        if (m_timerId >= MAX_TIMER_ID)
        {
            m_timerId = m_nmTimerInvalidId;
        }
        m_timerId = static_cast<uint16_t>(m_timerId + 1U);
    } while (m_timerInfoMap.find(m_timerId) != m_timerInfoMap.end());
}
} // namespace nm
