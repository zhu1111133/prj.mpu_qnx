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
        m_instance = std::make_shared<std::thread>([this]() {
            while ((!m_stopped.load(std::memory_order_acquire)))
            {
                std::unique_lock<std::mutex> lock(m_run_mutex);
                m_run_cv.wait_for(lock, std::chrono::milliseconds(1000), [this]() {
                    return (m_running.load(std::memory_order_acquire)
                               || m_stopped.load(std::memory_order_acquire));
                });
                if (m_running.load(std::memory_order_acquire))
                {
                    if (get_callback())
                    {
                        lock.unlock();
                        m_cbk();
                        set_callback(nullptr);
                        lock.lock();
                    }
                    m_running.store(false, std::memory_order_release);
                    m_state.store(thread_state::E_AVAILABLE, std::memory_order_release);
                }
            }
        });

        m_is_success = true;
    }
    catch (const std::exception& e)
    {
        m_is_success = false;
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
    }
}

} // namespace someip
} // namespace com
} // namespace ara
