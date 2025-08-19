#include "thread_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
thread_impl::thread_impl(thread_state init_state)
    : m_is_success(false), m_state(init_state), m_cbk(nullptr), m_running(false), m_stopped(false)
{
}

thread_impl::~thread_impl()
{
    stop();
}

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
                weak_ptr_self_copy->m_run_cv.wait_for(lock, std::chrono::milliseconds(1000), [weak_ptr_self_copy]() {
                    bool ret = true;
                    if (weak_ptr_self_copy)
                    {
                        ret = (weak_ptr_self_copy->m_running.load(std::memory_order_acquire)
                               || weak_ptr_self_copy->m_stopped.load(std::memory_order_acquire));
                    }
                    return ret;
                });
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
    }
    catch (const std::exception& e)
    {
        std::cout << "could not initialize thread instance: exception occurred { exception:" << e.what() << "}"
                  << std::endl;
    }
}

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
                weak_ptr_self_copy->m_run_cv.wait_for(lock, std::chrono::milliseconds(1000), [weak_ptr_self_copy]() {
                    bool ret = true;
                    if (weak_ptr_self_copy)
                    {
                        ret = (weak_ptr_self_copy->m_running.load(std::memory_order_acquire)
                               || weak_ptr_self_copy->m_stopped.load(std::memory_order_acquire));
                    }
                    return ret;
                });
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
    }
    catch (const std::exception& e)
    {
        std::cout << "could not initialize thread instance: exception occurred { exception:" << e.what() << "}"
                  << std::endl;
    }
}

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

void thread_impl::set_callback(const std::function<void(void)>& cbk)
{
    std::lock_guard<std::mutex> lock(m_cbk_mutex);
    m_cbk = cbk;
}

std::function<void(void)> thread_impl::get_callback()
{
    std::lock_guard<std::mutex> lock(m_cbk_mutex);
    return m_cbk;
}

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
}

} // namespace someip
} // namespace com
} // namespace ara
