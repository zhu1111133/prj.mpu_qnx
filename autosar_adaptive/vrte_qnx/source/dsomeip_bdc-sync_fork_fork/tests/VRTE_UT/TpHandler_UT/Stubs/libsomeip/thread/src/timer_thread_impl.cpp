#include "timer_thread_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
std::function<void(void)> timer_thread_impl::m_reset_handler;
std::function<void(void)> timer_thread_impl::m_start_timer_handler;

timer_thread_impl::timer_thread_impl(thread_state init_state)
    : m_state(init_state),
      m_cbk(nullptr),
      m_destroy(false),
      m_is_periodic(false),
      m_running(false),
      m_stop(false),
      m_restart(false),
      m_interval(std::chrono::microseconds(0))
{
}

timer_thread_impl::~timer_thread_impl()
{
    stop();
}

void timer_thread_impl::init()
{
    try
    {
        auto weak_ptr_self = std::weak_ptr<timer_thread_impl>(shared_from_this());
        m_instance         = std::make_shared<std::thread>([weak_ptr_self]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            while ((weak_ptr_self_copy) && (!weak_ptr_self_copy->m_destroy))
            {
                std::unique_lock<std::mutex> run_lk(weak_ptr_self_copy->m_run_cv_mutex);
                weak_ptr_self_copy->m_run_cv.wait(run_lk, [weak_ptr_self_copy]() {
                    bool ret = true;
                    if (weak_ptr_self_copy)
                    {
                        ret = (weak_ptr_self_copy->m_running || weak_ptr_self_copy->m_destroy);
                    }
                    return ret;
                });

                if ((weak_ptr_self_copy) && (weak_ptr_self_copy->m_running.load(std::memory_order_acquire)))
                {
                    run_lk.unlock();

                    while ((weak_ptr_self_copy) && (!weak_ptr_self_copy->m_stop))
                    {
                        std::unique_lock<std::mutex> restart_lk(weak_ptr_self_copy->m_restart_cv_mutex);
                        auto now = std::chrono::high_resolution_clock::now();

                        weak_ptr_self_copy->m_restart_cv.wait_until(restart_lk,
                                                                    (now + weak_ptr_self_copy->get_timer_interval()),
                                                                    [weak_ptr_self_copy]() {
                                                                        bool ret = true;
                                                                        if (weak_ptr_self_copy)
                                                                        {
                                                                            ret = (weak_ptr_self_copy->m_restart
                                                                                   || weak_ptr_self_copy->m_stop);
                                                                        }
                                                                        return ret;
                                                                    });

                        if (weak_ptr_self_copy == nullptr)
                        {
                            break;
                        }

                        if (weak_ptr_self_copy->m_stop)
                        {
                            break;
                        }

                        if (weak_ptr_self_copy->m_restart)
                        {
                            weak_ptr_self_copy->m_restart = false;
                            continue;
                        }

                        restart_lk.unlock();

                        if (m_reset_handler)
                        {
                            m_reset_handler();
                        }
                        if (weak_ptr_self_copy->get_callback())
                        {
                            weak_ptr_self_copy->m_cbk();
                        }
                        if (m_reset_handler)
                        {
                            m_reset_handler = nullptr;
                            break;
                        }

                        if (!weak_ptr_self_copy->m_is_periodic)
                        {
                            break;
                        }
                    }

                    if (weak_ptr_self_copy)
                    {
                        run_lk.lock();
                        weak_ptr_self_copy->m_running.store(false, std::memory_order_release);

                        if (weak_ptr_self_copy->m_state.load(std::memory_order_acquire) == thread_state::E_FOR_RETURN)
                        {
                            run_lk.unlock();
                            weak_ptr_self_copy->reset_timer_thread();
                        }
                        else
                        {
                            weak_ptr_self_copy->set_callback(nullptr);
                        }
                    }
                }
            }
        });
    }
    catch (const std::exception& e)
    {
        std::cout << "exception occurred in timer_thread_impl::init { exception:" << e.what() << "}" << std::endl;
    }
}

void timer_thread_impl::stop()
{
    m_reset_handler = nullptr;
    if (!m_destroy)
    {
        m_start_timer_handler   = nullptr;
        m_stop_timer_handler    = nullptr;
        m_restart_timer_handler = nullptr;
        {
            std::lock_guard<std::mutex> restart_lk(m_restart_cv_mutex);
            m_stop = true;
        }
        m_restart_cv.notify_one();
        {
            std::lock_guard<std::mutex> run_lk(m_run_cv_mutex);
            m_destroy = true;
        }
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

void timer_thread_impl::set_callback(const std::function<void(void)>& cbk)
{
    std::lock_guard<std::mutex> lock(m_cbk_mutex);
    m_cbk = cbk;
}

void timer_thread_impl::set_timer_interval(const std::chrono::microseconds interval)
{
    std::lock_guard<std::mutex> lock(m_interval_mutex);
    m_interval = interval;
}

std::function<void(void)> timer_thread_impl::get_callback()
{
    std::lock_guard<std::mutex> lock(m_cbk_mutex);
    return m_cbk;
}

std::chrono::microseconds timer_thread_impl::get_timer_interval()
{
    std::lock_guard<std::mutex> lock(m_interval_mutex);
    return m_interval;
}

void timer_thread_impl::start_timer(const std::function<void(void)>& cbk)
{
    if (m_start_timer_handler)
    {
        m_start_timer_handler();
    }
    std::unique_lock<std::mutex> run_lk(m_run_cv_mutex);
    if (!m_running.load(std::memory_order_acquire))
    {
        m_running.store(true, std::memory_order_release);
        run_lk.unlock();
        set_callback(cbk);
        {
            std::lock_guard<std::mutex> restart_lk(m_restart_cv_mutex);
            m_stop    = false;
            m_restart = false;
        }
        m_run_cv.notify_one();
    }
}

void timer_thread_impl::reset_timer_thread()
{
    std::unique_lock<std::mutex> run_lk(m_run_cv_mutex);
    if (!m_running.load(std::memory_order_acquire))
    {
        run_lk.unlock();
        set_callback(nullptr);
        {
            std::lock_guard<std::mutex> restart_lk(m_restart_cv_mutex);
            m_stop    = false;
            m_restart = false;
        }
        set_timer_interval(std::chrono::microseconds(0));
        m_state.store(thread_state::E_AVAILABLE, std::memory_order_release);
    }
}

void timer_thread_impl::set_timer(const std::chrono::microseconds interval, const bool is_periodic)
{
    if (interval.count() > 0)
    {
        set_timer_interval(interval);
        m_is_periodic = is_periodic;
    }
}

void timer_thread_impl::set_timer(const std::chrono::milliseconds interval, const bool is_periodic)
{
    set_timer(std::chrono::duration_cast<std::chrono::microseconds>(interval), is_periodic);
}

void timer_thread_impl::set_timer(const std::chrono::seconds interval, const bool is_periodic)
{
    set_timer(std::chrono::duration_cast<std::chrono::microseconds>(interval), is_periodic);
}

void timer_thread_impl::stop_timer()
{
    if (m_stop_timer_handler)
    {
        m_stop_timer_handler();
    }
    std::unique_lock<std::mutex> run_lk(m_run_cv_mutex);
    if (m_running.load(std::memory_order_acquire))
    {
        run_lk.unlock();
        {
            std::lock_guard<std::mutex> restart_lk(m_restart_cv_mutex);
            m_stop = true;
        }
        m_restart_cv.notify_one();
    }
}

void timer_thread_impl::restart_timer()
{
    if (m_restart_timer_handler)
    {
        m_restart_timer_handler();
    }
    std::unique_lock<std::mutex> run_lk(m_run_cv_mutex);
    if (m_running.load(std::memory_order_acquire))
    {
        run_lk.unlock();
        {
            std::lock_guard<std::mutex> restart_lk(m_restart_cv_mutex);
            m_restart = true;
        }
        m_restart_cv.notify_one();
    }
}

bool timer_thread_impl::is_running()
{
    return (m_running.load(std::memory_order_acquire));
}

void timer_thread_impl::reset_instance_stub(std::function<void(void)> cbk)
{
    m_reset_handler = cbk;
}

void timer_thread_impl::set_start_timer_handler_stub(std::function<void(void)> start_timer_handler)
{
    m_start_timer_handler = start_timer_handler;
}

void timer_thread_impl::set_stop_timer_handler_stub(std::function<void(void)> stop_timer_handler)
{
    m_stop_timer_handler = stop_timer_handler;
}

void timer_thread_impl::set_restart_timer_handler_stub(std::function<void(void)> restart_timer_handler)
{
    m_restart_timer_handler = restart_timer_handler;
}

} // namespace someip
} // namespace com
} // namespace ara