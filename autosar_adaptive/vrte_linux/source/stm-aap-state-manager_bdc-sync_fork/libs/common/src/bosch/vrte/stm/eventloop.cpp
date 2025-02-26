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
/// @file      libs/common/src/bosch/vrte/stm/eventloop.cpp
/// @brief     A base class which is used to roll out event with clock
///            monotonic timeout.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/eventloop.hpp"

#include <thread>  // std::this_thread::sleep_for()

namespace bosch
{
namespace vrte
{
namespace stm
{

// Private event the event loop sends to itself to indicate shutdown.
constexpr uint64_t EV_EVENT_THREAD_STOP = EV_VERSION | EV_ALL | 0UL | 0xDEAD00000UL;

// Private event the event loop sends to itself to indicate ignoring events.
constexpr uint64_t EV_EVENT_THREAD_IGNORE = EV_VERSION | EV_ALL | 0UL | 0xFEED00000UL;

CEventLoop::CEventLoop(callback_t                f_callback,
                       CLogger::Context          f_logContext,
                       const std::string&        f_name,
                       std::chrono::milliseconds f_pushTimeout,
                       uint32_t                  f_maxQueueElements)
    : m_callback(f_callback)
    , m_logContext(f_logContext)
    , m_name(f_name)
    , m_thread(f_name + "_Events_Ref", f_name + "_Events")
    , m_pushTimeout(f_pushTimeout)
    , m_queueMaxSize(f_maxQueueElements)
{
}

CEventLoop::~CEventLoop()
{
    stop();
}

void CEventLoop::start()
{
    if (!m_thread.isRunning())
    {
        CLogger(CLogger::LogLevel::Debug, m_logContext, __FILE__, __LINE__, __func__).getStream()
            << "Starting event processing thread for " << quote(m_name);

        if (!m_thread.start(&CEventLoop::eventThread, this))
        {
            CLogger(CLogger::LogLevel::Error, m_logContext, __FILE__, __LINE__, __func__).getStream()
                << "Thread " << quote(m_name) << " was not created.";
        }
    }
}

void CEventLoop::push(uint64_t f_event, const std::string& f_data)
{
    std::unique_lock<std::mutex> guard(m_queueMutex);

    // We add events until the queue is full, no matter whether the consumer
    // thread has been started or not.
    if (m_queue.size() < m_queueMaxSize)
    {
        m_queue.push({f_event, f_data});

        const auto queueSizePercentage = (m_queue.size() * 100U) / m_queueMaxSize;
        if (queueSizePercentage >= 90U)
        {
            CLogger(CLogger::LogLevel::Warn, m_logContext, __FILE__, __LINE__, __func__).getStream()
                << m_name << ": "
                << "current queue size is (" << m_queue.size() << ") and queue is full with: " << queueSizePercentage
                << "%";
        }

        guard.unlock();
        m_condition.notify_one();
    }
    else
    {
        if (!m_thread.isRunning())
        {
            // If the queue is full without the consumer running we return right away.
            // This will lead to the event being dropped.
            CLogger(CLogger::LogLevel::Error, m_logContext, __FILE__, __LINE__, __func__).getStream()
                << m_name << ": "
                << "pushing " << strevent(f_event, f_data) << " failed: queue is full "
                << "and consumer thread is not running."
                << " current queue size is: " << m_queue.size();
        }
        else
        {
            // If the thread is running we wait for a given amount of time.
            // But if that time is over, the event will still be dropped and
            // an error trace being produced.
            static const std::chrono::milliseconds waitInterval(100);
            std::chrono::milliseconds              timeLeft = m_pushTimeout;
            while (m_queue.size() >= m_queueMaxSize && timeLeft.count() > 0)
            {
                guard.unlock();
                std::this_thread::sleep_for(waitInterval);
                timeLeft -= waitInterval;
                guard.lock();
            }

            if (timeLeft.count() > 0)
            {
                m_queue.push({f_event, f_data});

                guard.unlock();
                m_condition.notify_one();
            }
            else
            {
                CLogger(CLogger::LogLevel::Error, m_logContext, __FILE__, __LINE__, __func__).getStream()
                    << m_name << ": "
                    << "pushing " << strevent(f_event, f_data) << " failed: queue is full "
                    << "(timeout: " << m_pushTimeout.count() << "ms)."
                    << " current queue size is: " << m_queue.size();
            }
        }
    }
}

void CEventLoop::stop()
{
    CLogger(CLogger::LogLevel::Debug, m_logContext, __FILE__, __LINE__, __func__).getStream() << m_name;

    if (m_thread.isRunning())
    {
        // This is a special event that is pushed even if the queue is full.
        std::unique_lock<std::mutex> guard(m_queueMutex);
        m_queue.push({EV_EVENT_THREAD_STOP, std::string()});
        guard.unlock();
        m_condition.notify_one();

        // Wait for thread to terminate.
        m_thread.join();
    }
}

void CEventLoop::ignoreEvents()
{
    CLogger(CLogger::LogLevel::Debug, m_logContext, __FILE__, __LINE__, __func__).getStream() << m_name;

    if (m_thread.isRunning())
    {
        push(EV_EVENT_THREAD_IGNORE);
    }
}

void CEventLoop::eventThread()
{
    CLogger(CLogger::LogLevel::Debug, m_logContext, __FILE__, __LINE__, __func__).getStream() << m_name;

    bool stopThread    = false;
    bool forwardEvents = true;

    while (!stopThread)
    {
        // We start the loop by checking if the queue has received any elements
        // before this thread was started.
        Event event;
        while (nextEventFromQueue(event))
        {
            if (EV_EVENT_THREAD_STOP == event.event)
            {
                // This is a special event, indicating that the thread should stop.
                stopThread = true;
                break;
            }

            if (EV_EVENT_THREAD_IGNORE == event.event)
            {
                // This is a special event, indicating that the thread should stop
                // forwarding events.
                forwardEvents = false;
            }

            if (forwardEvents)
            {
                m_callback(event.event, event.data);
            }
        }

        if (!stopThread)
        {
            // Wait for more events.
            std::unique_lock<std::mutex> guard(m_queueMutex);
            m_condition.wait(guard, [this] { return !m_queue.empty(); });
        }
    }
}

bool CEventLoop::nextEventFromQueue(Event& f_event)
{
    std::lock_guard<std::mutex> guard(m_queueMutex);
    auto                        anyEventExists(!m_queue.empty());

    if (anyEventExists)
    {
        f_event = m_queue.front();
        m_queue.pop();
    }

    return anyEventExists;
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
