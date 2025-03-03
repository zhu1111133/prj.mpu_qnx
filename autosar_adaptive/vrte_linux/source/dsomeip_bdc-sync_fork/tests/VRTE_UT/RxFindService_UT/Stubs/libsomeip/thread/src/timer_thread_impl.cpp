#include "timer_thread_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 * \param[in] init_state Initial state of the timer thread
 */
timer_thread_impl::timer_thread_impl(thread_state init_state)
    : m_is_success(false),
      m_state(init_state),
      m_cbk(nullptr),
      m_destroy(false),
      m_is_periodic(false),
      m_running(false),
      m_stop(false),
      m_restart(false),
      m_interval(std::chrono::microseconds(0)),
      m_start_pt(0)
{
}

/**
 * \brief Destructor
 */
timer_thread_impl::~timer_thread_impl()
{
    std::unique_lock<std::mutex> lock(m_run_cv_mutex);
    m_stop = true;

    // if stop() is not yet executed
    if (!m_destroy)
    {
        lock.unlock();
        stop();
    }
}

/**
 * \brief initializes timer_thread_impl
 */
void timer_thread_impl::init()
{
}

/**
 * \brief stop running timer/threads
 */
void timer_thread_impl::stop()
{
    std::unique_lock<std::mutex> lock(m_run_cv_mutex);

    // stop running timer
    m_stop = true;

    // stop m_instance loop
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

/**
 * \brief Set callback function to be invoked when timer expired
 * \param[in] cbk Function to be called when timer expires
 */
void timer_thread_impl::set_callback(const std::function<void(void)>& cbk)
{
    m_cbk = cbk;
}

/**
 * \brief Set timer interval in microseconds unit
 * \param[in] The interval/delay to be set in microseconds unit
 */
void timer_thread_impl::set_timer_interval(const std::chrono::microseconds interval)
{
    m_interval = interval;
}

/**
 * \brief Get callback function to be invoked when timer expired
 * \return cbk Function to be called when timer expires
 */
std::function<void(void)> timer_thread_impl::get_callback()
{
    return m_cbk;
}

/**
 * \brief Get timer interval in microseconds unit
 * \return The interval/delay  in microseconds unit
 */
std::chrono::microseconds timer_thread_impl::get_timer_interval()
{
    return m_interval;
}

/**
 * \brief Signals the thread to run the set callback
 * \param[in] cbk Function to be called when timer expires
 */
void timer_thread_impl::start_timer(const std::function<void(void)>& cbk)
{
    std::lock_guard<std::mutex> run_lk(m_run_cv_mutex);
    if (!m_running)
    {
        m_running = true;
        set_callback(cbk);
        m_stop       = false;
        m_restart    = false;
        m_start_pt   = 0;
        elapsed_time = 0;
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
            else
                std::cout << "timer thread impl expired" << std::endl;

            if (continue_exec)
            {
                std::unique_lock<std::mutex> lock(weak_ptr_self_copy->m_run_cv_mutex);
                while ((continue_exec) && (!weak_ptr_self_copy->m_destroy) && (!weak_ptr_self_copy->m_stop))
                {
                    if (weak_ptr_self_copy->m_interval.count() > 0
                        && weak_ptr_self_copy->elapsed_time < weak_ptr_self_copy->m_interval.count())
                    {
                        if (weak_ptr_self_copy->m_restart)
                        {
                            weak_ptr_self_copy->elapsed_time = 0;
                            weak_ptr_self_copy->m_restart    = false;
                        }
                        else
                        {
                            weak_ptr_self_copy->elapsed_time += 500;
                        }

                        lock.unlock();
                        std::this_thread::sleep_for(std::chrono::microseconds(500));
                        lock.lock();
                    }
                    else if (weak_ptr_self_copy->m_interval.count() > 0 && weak_ptr_self_copy->m_cbk)
                    {
                        if (weak_ptr_self_copy->m_is_periodic)
                        {
                            weak_ptr_self_copy->elapsed_time = 0;
                        }
                        else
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

/**
 * \brief Resets threads setting to default
 *
 */
void timer_thread_impl::reset_timer_thread()
{
    std::unique_lock<std::mutex> run_lk(m_run_cv_mutex);
    if (!m_running.load(std::memory_order_acquire))
    {
        set_callback(nullptr);
        m_stop       = false;
        m_restart    = false;
        m_start_pt   = 0;
        elapsed_time = 0;
        set_timer_interval(std::chrono::microseconds(0));
    }
}

/**
 * \brief Sets the interval or delay when executing the callback function
 *
 * \param interval      The interval/delay to be set in microseconds unit
 * \param is_periodic   Set to true to invoke callback function periodically, and false to invoke it once
 */
void timer_thread_impl::set_timer(const std::chrono::microseconds interval, const bool is_periodic)
{
    std::lock_guard<std::mutex> run_lk(m_run_cv_mutex);
    if (interval.count() > 0)
    {
        set_timer_interval(interval);
        m_is_periodic = is_periodic;
    }
}

/**
 * \brief Sets the interval or delay when executing the callback function
 *
 * \param interval      The interval/delay to be set in milliseconds unit
 * \param is_periodic   Set to true to invoke callback function periodically, and false to invoke it once
 */
void timer_thread_impl::set_timer(const std::chrono::milliseconds interval, const bool is_periodic)
{
    set_timer(std::chrono::duration_cast<std::chrono::microseconds>(interval), is_periodic);
}

/**
 * \brief Sets the interval or delay when executing the callback function
 *
 * \param interval      The interval/delay to be set in seconds unit
 * \param is_periodic   Set to true to invoke callback function periodically, and false to invoke it once
 */
void timer_thread_impl::set_timer(const std::chrono::seconds interval, const bool is_periodic)
{
    set_timer(std::chrono::duration_cast<std::chrono::microseconds>(interval), is_periodic);
}

/**
 * \brief Stops the timer and the invocation of the callback function
 */
void timer_thread_impl::stop_timer()
{
    std::unique_lock<std::mutex> lock(m_run_cv_mutex);
    if (m_running.load(std::memory_order_acquire))
    {
        m_stop = true;
    }
}

/**
 * \brief Restarts the timer and the invocation of the callback function
 */
void timer_thread_impl::restart_timer()
{
    std::lock_guard<std::mutex> run_lk(m_run_cv_mutex);
    if (m_running.load(std::memory_order_acquire))
    {
        m_restart = true;
    }
    else
        std::cout << "timer is not running " << std::endl;
}

/**
 * \brief Returns the remaining time before the invocation of callback
 *
 * \return The remaining time before the invocation of callback in microseconds unit
 */
uint32_t timer_thread_impl::get_remaining_time()
{
    uint32_t ret{0};
    {
        std::lock_guard<std::mutex> run_lk(m_run_cv_mutex);
        if (get_timer_interval().count() > elapsed_time)
        {
            ret = static_cast<uint32_t>(get_timer_interval().count() - elapsed_time);
        }
    }

    return ret;
}

/**
 * \brief Checks if the thread's activity is running
 *
 * \return True when the timer and callback is already invoked or started, otherwise False
 */
bool timer_thread_impl::is_running()
{
    bool ret{false};
    {
        std::lock_guard<std::mutex> run_lk(m_run_cv_mutex);
        ret = m_running.load(std::memory_order_acquire);
    }
    return ret;
}

} // namespace someip
} // namespace com
} // namespace ara