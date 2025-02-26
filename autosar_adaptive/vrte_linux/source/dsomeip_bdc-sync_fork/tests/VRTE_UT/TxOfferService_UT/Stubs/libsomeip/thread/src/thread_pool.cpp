#include "thread_pool.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 *
 */
thread_pool::thread_pool() : m_stop_thread_pool(false)
{
}


/**
 * \brief Frees threads used
 *
 */
void thread_pool::stop()
{
    for (auto& thread : m_thread_pool)
    {
        if (thread)
        {
            thread->stop();
        }
    }
    m_thread_pool.clear();
    m_run_count = 0;
    m_run_mode = thread_pool_mode::DEFAULT;
    m_run_cbk = nullptr;
}

void thread_pool::set_max_size(size_t thread_pool_size, size_t /*dispatcher_pool_size*/)
{
    // Initialize thread pool
    m_thread_pool_size = thread_pool_size;
}

/**
 * \brief Gets a single thread from the thread pool
 * \return A weak pointer to a thread in the thread pool
 */
std::weak_ptr<thread_impl> thread_pool::get_thread()
{
    std::weak_ptr<thread_impl> ret_ptr;

    if (m_thread_pool_size == 99)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    if ((m_thread_pool_size > 0) && (m_thread_pool.size() < m_thread_pool_size))
    {
        try
        {
            auto pool_it = m_thread_pool.emplace(m_thread_pool.end(),
                                                 std::make_shared<thread_impl>(thread_state::E_IN_USE));
            (*pool_it)->init();
            ret_ptr = *pool_it;
        }
        catch (const std::exception& e)
        {
            std::cout << "Failed to create thread_impl"
                      << "\n";
        }
    }

    return ret_ptr;
}

} // namespace someip
} // namespace com
} // namespace ara
