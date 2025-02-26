//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#include "thread_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 *
 * \param[in] init_state Initial state of the thread
 */
thread_impl::thread_impl(thread_state init_state)
    : m_is_success(false), m_state(init_state), m_cbk(nullptr), m_running(false), m_stopped(false)
{
}

/**
 * \brief Destructor of thread class which frees re-usable thread
 *
 */
thread_impl::~thread_impl()
{
    stop();
}

/**
 * \brief initializes thread_impl
 */
void thread_impl::init()
{
    try
    {
        auto weak_ptr_self = std::weak_ptr<thread_impl>(shared_from_this());
        m_instance         = std::make_shared<std::thread>([weak_ptr_self]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            while ((weak_ptr_self_copy) && (!weak_ptr_self_copy->m_stopped.load(std::memory_order_acquire)))
            {
                std::unique_lock<std::mutex> lock(weak_ptr_self_copy->m_run_mutex);
                static_cast<void>(
                    weak_ptr_self_copy->m_run_cv.wait_for(lock, std::chrono::milliseconds(1000), [weak_ptr_self_copy]() {
                        bool ret = true;
                        if (weak_ptr_self_copy)
                        {
                            ret = (weak_ptr_self_copy->m_running.load(std::memory_order_acquire)
                                   || weak_ptr_self_copy->m_stopped.load(std::memory_order_acquire));
                        }
                        else
                        {
                            LOG_DEBUG("could not proceed active thread condition wait_for() : thread_impl object "
                                              "already expired")
                        }
                        return ret;
                    }));
                if ((weak_ptr_self_copy) && (weak_ptr_self_copy->m_running.load(std::memory_order_acquire)))
                {
                    if (weak_ptr_self_copy->get_callback())
                    {
                        lock.unlock();
                        weak_ptr_self_copy->m_cbk();
                        weak_ptr_self_copy->set_callback(nullptr);
                        lock.lock();
                    }
                    weak_ptr_self_copy->m_running.store(false, std::memory_order_release);
                    weak_ptr_self_copy->m_state.store(thread_state::E_AVAILABLE, std::memory_order_release);
                }
            }
        });
#ifdef _POSIX_THREADS
        // move m_instance from shared_ptr to std::thread
        std::thread thread_converted = std::move(*m_instance.get());
        // name the thread
        pthread_t temp_thread   = thread_converted.native_handle();
        std::string thread_name = "worker_th" + std::to_string(thread_counter);
        thread_counter += 1;
        if (thread_counter > 100)
        {
            thread_counter = 0;
        }
        (void)pthread_setname_np(temp_thread, thread_name.c_str());
        // move back to shared_ptr
        m_instance = std::make_shared<std::thread>(std::move(thread_converted));
#endif
        m_is_success = true;
    }
    catch (const std::exception& e)
    {
        m_is_success = false;
        LOG_ERROR("could not initialize thread instance: exception occurred { exception:" << e.what() << "}")
    }
}

/**
 * \brief initializes thread_impl with condition_variable
 *
 * \param[in] available_cv Condition variable to notify if thread is available for use again
 */
void thread_impl::init(std::condition_variable& available_cv)
{
    try
    {
        auto weak_ptr_self = std::weak_ptr<thread_impl>(shared_from_this());
        m_instance         = std::make_shared<std::thread>([weak_ptr_self, &available_cv]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            while ((weak_ptr_self_copy) && (!weak_ptr_self_copy->m_stopped.load(std::memory_order_acquire)))
            {
                std::unique_lock<std::mutex> lock(weak_ptr_self_copy->m_run_mutex);
                static_cast<void>(
                    weak_ptr_self_copy->m_run_cv.wait_for(lock, std::chrono::milliseconds(1000), [weak_ptr_self_copy]() {
                        bool ret = true;
                        if (weak_ptr_self_copy)
                        {
                            ret = (weak_ptr_self_copy->m_running.load(std::memory_order_acquire)
                                   || weak_ptr_self_copy->m_stopped.load(std::memory_order_acquire));
                        }
                        else
                        {
                            LOG_DEBUG("could not proceed active thread condition wait_for() : thread_impl object "
                                              "already expired")
                        }
                        return ret;
                    }));
                if ((weak_ptr_self_copy) && (weak_ptr_self_copy->m_running.load(std::memory_order_acquire)))
                {
                    if (weak_ptr_self_copy->get_callback())
                    {
                        lock.unlock();
                        weak_ptr_self_copy->m_cbk();
                        weak_ptr_self_copy->set_callback(nullptr);
                        lock.lock();
                    }
                    weak_ptr_self_copy->m_running.store(false, std::memory_order_release);
                    weak_ptr_self_copy->m_state.store(thread_state::E_AVAILABLE, std::memory_order_release);
                }
                available_cv.notify_one();
            }
        });
#ifdef _POSIX_THREADS
        // move m_instance from shared_ptr to std::thread
        std::thread thread_converted = std::move(*m_instance.get());
        // name the thread
        pthread_t temp_thread   = thread_converted.native_handle();
        std::string thread_name = "worker_th" + std::to_string(thread_counter);
        thread_counter += 1;
        if (thread_counter > 100)
        {
            thread_counter = 0;
        }
        (void)pthread_setname_np(temp_thread, thread_name.c_str());
        // move back to shared_ptr
        m_instance = std::make_shared<std::thread>(std::move(thread_converted));
#endif
        m_is_success = true;
    }
    catch (const std::exception& e)
    {
        m_is_success = false;
        LOG_ERROR("could not initialize thread instance: exception occurred { exception:" << e.what() << "}")
    }
}

/**
 * \brief Frees re-usable thread
 *
 */
void thread_impl::stop()
{
    std::unique_lock<std::mutex> lock(m_run_mutex);
    if (!m_stopped.load(std::memory_order_acquire))
    {
        while (m_running.load(std::memory_order_acquire))
        {
            lock.unlock();
            std::this_thread::yield();
            lock.lock();
        }
        m_stopped.store(true, std::memory_order_release);
        lock.unlock();
        m_run_cv.notify_one();
        if (m_instance)
        {
            while (!m_instance->joinable())
            {
                std::this_thread::yield();
            }
            m_instance->join();
        }
    }
}

/**
 * \brief Set callback function to be invoked
 * \param[in] cbk Function to be called
 */
void thread_impl::set_callback(const std::function<void(void)>& cbk)
{
    std::lock_guard<std::mutex> lock(m_cbk_mutex);
    m_cbk = cbk;
}

/**
 * \brief Get callback function to be invoked
 * \return cbk Function to be called
 */
std::function<void(void)> thread_impl::get_callback()
{
    std::lock_guard<std::mutex> lock(m_cbk_mutex);
    return m_cbk;
}

/**
 * \brief Registers the callback passed as parameter then calls it using the re-usable thread
 *
 * \param[in] cbk Callback to be registered
 */
void thread_impl::run(const std::function<void(void)>& cbk)
{
    std::unique_lock<std::mutex> lock(m_run_mutex);
    if (!m_running.load(std::memory_order_acquire))
    {
        set_callback(cbk);
        m_running.store(true, std::memory_order_release);
        lock.unlock();
        m_run_cv.notify_one();
    }
    else
    {
        lock.unlock();
        LOG_DEBUG("registering callback failed : thread already started")
    }
}
int thread_impl::thread_counter = 0;
} // namespace someip
} // namespace com
} // namespace ara
