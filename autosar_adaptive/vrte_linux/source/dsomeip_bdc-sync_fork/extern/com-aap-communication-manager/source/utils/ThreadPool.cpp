/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "utils/ThreadPool.hpp"

#include <algorithm>

namespace com
{
namespace utils
{
ThreadPool::~ThreadPool()
{
    stop();
}

void ThreadPool::start(size_t threadCount)
{
    if (m_stopThreads)
    {
        m_stopThreads = false;
        for (unsigned int i = 0U; i < threadCount; i++)
        {
            std::thread t(&ThreadPool::threadWorker, this);
            m_threads.emplace_back(std::move(t));
        }
    }
}

void ThreadPool::stop()
{
    if (!m_stopThreads)
    {
        std::unique_lock<std::mutex> lk(m_poolMutex);
        m_stopThreads = true;
        lk.unlock();
        m_poolCv.notify_all();

        for (auto& thread : m_threads)
        {
            if (thread.joinable())
            {
                thread.join();
            }
        }
        m_threads.clear();
    }
}

void ThreadPool::notify()
{
    std::unique_lock<std::mutex> lk(m_poolMutex);

    if (!m_stopThreads)
    {
        m_callbacksCount++;
        lk.unlock();
        m_poolCv.notify_one();
    }
}

void ThreadPool::registerCallback(std::function<bool()> callback)
{
    m_methodsCallback = callback;
}

void ThreadPool::threadWorker()
{
    std::unique_lock<std::mutex> lk(m_poolMutex);
    while (!m_stopThreads)
    {
        m_poolCv.wait(lk, [this] { return (m_callbacksCount > 0 || m_stopThreads == true); });
        if (!m_stopThreads)
        {
            m_callbacksCount--;
            lk.unlock();
            m_methodsCallback();
            lk.lock();
        }
    }
}

} // namespace utils
} // namespace com
