/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_UTILS_CALLBACKDISPATCHER_HPP
#define COM_UTILS_CALLBACKDISPATCHER_HPP

#include "pipc/utils/Semaphore.hpp"

#include <functional>
#include <memory>
#include <thread>

namespace com
{
namespace utils
{
/**
 * @brief A CallbackDispatcher to asynchronously process callbacks.
 *
 * This class owns a separate thread, which handles requests to invoke a given callback.
 * The CallbackDispatcher thread is triggered by a semaphore to call the registered callback.
 *
 */
class CallbackDispatcher final
{
    using Semaphore = pipc::utils::Semaphore;

public:
    /** @brief Constructor to initialize the class members. */
    CallbackDispatcher() : semaphore_(0, 0), stop_(true)
    {
    }

    /** @brief Copy constructor not allowed. */
    CallbackDispatcher(const CallbackDispatcher&) = delete;

    /** @brief Move constructor not allowed. */
    CallbackDispatcher(CallbackDispatcher&&) = delete;

    /** @brief destructor to stop the thread (if not already stopped). */
    ~CallbackDispatcher()
    {
        stop();
    }

    /** @brief Copy assignment operator not allowed. */
    CallbackDispatcher& operator=(const CallbackDispatcher&) = delete;

    /** @brief Move assignment operator not allowed. */
    CallbackDispatcher& operator=(CallbackDispatcher&&) = delete;

    /** @brief Create the thread. */
    void start()
    {
        if (stop_)
        {
            stop_   = false;
            thread_ = std::make_unique<std::thread>(&CallbackDispatcher::loop, this);
        }
    }

    /** @brief Signalize stop (if not already done) and posts the semaphore to break and join the thread loop. */
    void stop()
    {
        if (!stop_)
        {
            stop_ = true;
            semaphore_.post();
            thread_->join();
        }
    }

    /** @brief Post the semaphore to call the registered handler. */
    void notify()
    {
        semaphore_.post();
    }

    /** @brief Register a callback function. */
    void registerCallback(std::function<void()> callback)
    {
        callback_ = callback;
    }

    /** @brief Thread loop. */
    void loop()
    {
        while (true)
        {
            // wait on semaphore post (notify or stop)
            semaphore_.wait();
            if (stop_)
            {
                break;
            }
            callback_();
        }
    }

private:
    /** @brief Worker thread. */
    std::unique_ptr<std::thread> thread_{};
    /** @brief A semaphore to wait on (notify or stop call). */
    Semaphore semaphore_;
    /** @brief Flag to end the loop and join the thread. */
    bool stop_;
    /** @brief Registered callback. */
    std::function<void()> callback_{};
};

} // namespace utils
} // namespace com
#endif // COM_UTILS_CALLBACKDISPATCHER_HPP
