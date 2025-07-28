//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_THREADPOOL_HPP
#define PIPC_SA_UTILS_THREADPOOL_HPP

#include "ErrorHandler.hpp"
#include "ListenerThread.hpp"
#include "pipc_sa/logger/Logger.hpp"

#include <array>
#include <cstddef>
#include <mutex>

namespace pipc_sa
{
namespace utils
{
/**
 * @brief Static size thread pool used for listener threads.
 *
 * @tparam N The maximum capacity of the thread pool.
 */
template<size_t N>
class ThreadPool
{
public:
    /**
     * @brief Default constructor.
     */
    ThreadPool() : threads_{}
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

    /** @brief Destructor, which stops the threads. */
    ~ThreadPool()
    {
        stopThreads();
    }

    /**
     * @brief Copy assignment operator not allowed.
     */
    ThreadPool& operator=(const ThreadPool&) = delete;

    /**
     * @brief Move assignment operator not allowed.
     */
    ThreadPool& operator=(ThreadPool&&) = delete;

    /** @brief Start the threads from the pool. */
    void startThreads()
    {
        for (size_t i = 0U; i < size_; i++)
        {
            if (threads_[i].isStarted())
            {
                ErrorHandler::CriticalError(ErrorType::kGeneral,
                                            "When preallocating the listener threads, a thread was already started");
            }
            threads_[i].start();
        }
    }

    /** @brief Stop the threads. */
    void stopThreads()
    {
        for (size_t i = 0U; i < size_; i++)
        {
            threads_[i].stop();
        }
    }

    /** @brief Get an available thread from the pool to execute the provided command.
     *
     * @return true If an available thread was found, false otherwise.
     */
    bool assignThreadToExecute(ListenerThread::ListenerCommand command, bool setCustomName = true)
    {
        for (size_t i = 0U; i < size_; i++)
        {
            if (threads_[i].startListening(command, setCustomName))
            {
                return true;
            }
        }
        // No thread available
        return false;
    }

    /** @brief Set the size of the pool.
     *
     * In case the size provided is bigger than the maximum capacity, it will be ignored.
     */
    void setPoolSize(const size_t size)
    {
        if (size <= N)
        {
            size_ = size;
        }
        else
        {
            PIPC_SA_LOG_WARN() << "ThreadPool:: The size provided to setPoolSize is bigger than the maximum supported!";
        }
    }

private:
    /** @brief Size of the thread pool */
    size_t size_{N};
    /** @brief Container with all the threads. */
    std::array<ListenerThread, N> threads_;
};

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_THREADPOOL_HPP