#include "timer_thread_impl.h"

namespace ara
{
namespace com
{
namespace someip
{

timer_thread_impl::timer_thread_impl(thread_state init_state)
    : m_is_stoppable_timer(true),
      m_state(init_state),
      m_cbk(nullptr),
      m_destroy(false),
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
        if (m_instance)
        {
            while (!m_instance->joinable())
            {
                std::this_thread::yield();
            }
            m_instance->join();
        }

        m_instance = std::make_shared<std::thread>([&]() {
            while ((!m_destroy))
            {
                std::unique_lock<std::mutex> run_lk(m_run_cv_mutex);
                m_run_cv.wait(run_lk, [&]() { return (m_running || m_destroy); });

                if (m_running.load(std::memory_order_acquire))
                {
                    run_lk.unlock();

                    while (!m_stop)
                    {
                        std::unique_lock<std::mutex> restart_lk(m_restart_cv_mutex);
                        auto now = std::chrono::high_resolution_clock::now();

                        m_restart_cv.wait_until(restart_lk, (now + m_interval), [&]() { return (m_restart || m_stop); });

                        if (m_stop)
                        {
                            break;
                        }

                        if (m_restart)
                        {
                            m_restart = false;
                            continue;
                        }

                        restart_lk.unlock();

                        if (m_cbk)
                        {
                            m_cbk();
                            break;
                        }
                    }

                    run_lk.lock();
                    m_running.store(false, std::memory_order_release);
                    run_lk.unlock();
                    reset_timer_thread();
                    set_callback(nullptr);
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
    if (!m_destroy)
    {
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

void timer_thread_impl::start_timer(const std::function<void(void)>& cbk)
{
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
    else
    {
        run_lk.unlock();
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
        set_timer_interval(std::chrono::seconds(0));
        m_state.store(thread_state::E_AVAILABLE, std::memory_order_release);
    }
    else
    {
        run_lk.unlock();
    }
}

void timer_thread_impl::set_timer(const std::chrono::seconds interval, const bool)
{
    set_timer_interval(std::chrono::duration_cast<std::chrono::microseconds>(interval));
}

void timer_thread_impl::stop_timer()
{
    if (m_stop_timer_handler)
    {
        m_stop_timer_handler();
    }
    if (m_is_stoppable_timer)
    {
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
        else
        {
            run_lk.unlock();
        }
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
    else
    {
        run_lk.unlock();
    }
}

bool timer_thread_impl::is_running()
{
    return (m_running.load(std::memory_order_acquire));
}

void timer_thread_impl::set_stoppable_timer(bool is_stoppable_timer)
{
    m_is_stoppable_timer = is_stoppable_timer;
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