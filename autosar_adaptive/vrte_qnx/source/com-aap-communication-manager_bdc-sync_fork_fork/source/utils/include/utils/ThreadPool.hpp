//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_UTILS_THREADPOOL_HPP
#define COM_UTILS_THREADPOOL_HPP

#include <atomic>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

namespace com
{
namespace utils
{
/**
 * \brief A generic ThreadPool class.
 *
 * This class offers a ThreadPool which is able to provide threads for executing callbacks.
 */
class ThreadPool final
{
public:
    /**
     * @brief Default constructor.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Due to the fact that std::mutex and std::condition_variable cannot be initialized with the default initializer in c++14, full initialization in constructor is not possible.", true_no_defect) */
    // clang-format on
    ThreadPool() : m_methodsCallback{}, m_threads{}, m_stopThreads{true}, m_callbacksCount{0}
    {
    }

    /**
     * @brief Copy constructor not allowed.
     */
    ThreadPool(const ThreadPool&) = delete;

    /**
     * @brief Move constructor not allowed.
     */
    ThreadPool(ThreadPool&&) = delete;

    /**
     * @brief Destructor.
     *
     * Cleanup of the used threads is performed in this function.
     */
    ~ThreadPool();

    /**
     * @brief Copy assignment operator not allowed.
     */
    ThreadPool& operator=(const ThreadPool&) = delete;

    /**
     * @brief Move assignment operator not allowed.
     */
    ThreadPool& operator=(ThreadPool&&) = delete;

    /**
     * @brief Start the thread pool.
     *
     * @param threadCount The no. of threads to start.
     */
    void start(size_t threadCount);

    /**
     * @brief Stop the thread pool.
     */
    void stop();

    /**
     * @brief Function to notify the threadPool.
     *
     * For every notification the registered callback gets invoked once.
     */
    void notify();

    /**
     * @brief Function to register the methods callback.
     *
     * @param callback Callback to the function that process methods call.
     */
    void registerCallback(std::function<bool()> callback);

private:
    std::function<bool()> m_methodsCallback;

    std::vector<std::thread> m_threads;

    // worker function consisting in a set of instructions executed by each working thread
    void threadWorker();

    // flag to stop threads
    std::atomic<bool> m_stopThreads;

    std::atomic<int> m_callbacksCount;

    // clang-format off
    /* RULECHECKER_comment(2, 2, check_incomplete_data_member_construction, "std::mutex and std::condition_variable cannot be initialized with the default initializer in c++14.", true_no_defect) */
    // clang-format on
    std::mutex m_poolMutex;
    std::condition_variable m_poolCv;
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_THREADPOOL_HPP
