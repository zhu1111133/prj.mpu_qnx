#include "timer_thread_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
std::function<void(uint32_t)> timer_thread_impl::m_timer_handler;
std::function<void(void)> timer_thread_impl::m_stop_timer_handler;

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
}

void timer_thread_impl::stop()
{
    m_timer_handler      = nullptr;
    m_stop_timer_handler = nullptr;

    std::unique_lock<std::mutex> lock(m_run_cv_mutex);
    m_stop    = true;
    m_destroy = true;

    if (m_instance)
    {
        while (m_running)
        {
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::microseconds(500));
            lock.lock();
        }

        while (!m_instance->joinable())
        {
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::microseconds(500));
            lock.lock();
        }

        if (m_instance->joinable())
        {
            m_instance->join();
        }
    }

    m_instance.reset();
    m_instance = nullptr;
}

void timer_thread_impl::set_callback(const std::function<void(void)>& cbk)
{
    m_cbk = cbk;
}

void timer_thread_impl::set_timer_interval(const std::chrono::microseconds interval)
{
    m_interval = interval;
}

std::function<void(void)> timer_thread_impl::get_callback()
{
    return m_cbk;
}

std::chrono::microseconds timer_thread_impl::get_timer_interval()
{
    return m_interval;
}

void timer_thread_impl::start_timer(const std::function<void(void)>& cbk)
{
    std::lock_guard<std::mutex> run_lk(m_run_cv_mutex);
    if (!m_running)
    {
        m_running = true;
        set_callback(cbk);
        m_stop    = false;
        m_restart = false;
    }
    else
    {
        LOG_DEBUG("starting timer failed : timer already running")
    }

    if (!m_instance)
    {
        auto weak_ptr_self = std::weak_ptr<timer_thread_impl>(shared_from_this());
        m_instance         = std::make_shared<std::thread>([weak_ptr_self]() {
            auto weak_ptr_self_copy = weak_ptr_self.lock();
            bool continue_exec{false};
            if (weak_ptr_self_copy)
            {
                continue_exec = true;
            }

            if (continue_exec)
            {
                std::unique_lock<std::mutex> lock(weak_ptr_self_copy->m_run_cv_mutex);

                while ((continue_exec) && (!weak_ptr_self_copy->m_destroy) && (!weak_ptr_self_copy->m_stop))
                {
                    if (weak_ptr_self_copy->m_interval.count() > 0
                        && (weak_ptr_self_copy->get_remaining_time() / TIME_ONE_SECOND_IN_MS_VAL)
                               > weak_ptr_self_copy->m_interval.count())
                    {
                        weak_ptr_self_copy->m_restart = false;
                    }
                    else if ((weak_ptr_self_copy->m_interval.count() > 0) && weak_ptr_self_copy->m_cbk)
                    {
                        if (!weak_ptr_self_copy->m_is_periodic)
                        {
                            continue_exec = false;
                        }
                        lock.unlock();
                        weak_ptr_self_copy->m_cbk();
                        lock.lock();
                    }

                    if (weak_ptr_self_copy->m_state.load(std::memory_order_acquire) == thread_state::E_FOR_RETURN)
                    {
                        weak_ptr_self_copy->m_stop = true;
                    }
                }

                weak_ptr_self_copy->m_running = false;
            }
        });
    }
}

void timer_thread_impl::reset_timer_thread()
{
}

void timer_thread_impl::set_timer(const std::chrono::microseconds interval, const bool is_periodic)
{
    std::lock_guard<std::mutex> run_lk(m_run_cv_mutex);
    if (interval.count() <= 0)
    {
        LOG_DEBUG("setting timer failed : interval is invalid { interval:" << interval.count() << "}")
    }
    else
    {
        set_timer_interval(interval);
        m_is_periodic = is_periodic;
    }
}

void timer_thread_impl::set_timer(const std::chrono::milliseconds interval, const bool is_periodic)
{
    if (m_timer_handler)
    {
        m_timer_handler(static_cast<uint32_t>(interval.count()));
    }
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
    std::unique_lock<std::mutex> lock(m_run_cv_mutex);
    if (m_running.load(std::memory_order_acquire))
    {
        m_stop = true;
    }
}

void timer_thread_impl::restart_timer()
{
    std::lock_guard<std::mutex> run_lk(m_run_cv_mutex);
    if (m_running.load(std::memory_order_acquire))
    {
        m_restart = true;
    }
}

uint32_t timer_thread_impl::get_remaining_time()
{
    uint32_t ret{0};

    if (m_interval.count() == (D_TEN_MS * TIME_ONE_SECOND_IN_MS_VAL))
    {
        ret = D_ONE_HUNDRED_MS * TIME_ONE_SECOND_IN_MS_VAL;
    }
    else if (m_interval.count() == (D_TWENTY_MS * TIME_ONE_SECOND_IN_MS_VAL))
    {
        ret = D_ONE_MS * TIME_ONE_SECOND_IN_MS_VAL;
    }

    return ret;
}

bool timer_thread_impl::is_running()
{
    bool ret{false};

    if ((m_interval.count() == (D_TEN_MS * TIME_ONE_SECOND_IN_MS_VAL))
        || (m_interval.count() == (D_TWENTY_MS * TIME_ONE_SECOND_IN_MS_VAL)))
    {
        ret = true;
    }
    return ret;
}

void timer_thread_impl::register_set_timer_stub(std::function<void(uint32_t)> handler)
{
    m_timer_handler = handler;
}

void timer_thread_impl::register_stop_timer_stub(std::function<void(void)> handler)
{
    m_stop_timer_handler = handler;
}

} // namespace someip
} // namespace com
} // namespace ara