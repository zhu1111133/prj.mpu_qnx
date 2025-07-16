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

#include "pipc/utils/Command.hpp"
#include "pipc/utils/ErrnoToReturnCode.hpp"
#include "pipc/utils/FastSemaphore.hpp"
#include "pipc/utils/Optional.hpp"
#include "pipc/utils/Placeholder.hpp"

#include <thread>

#ifndef PIPC_SD_LISTENERTHREAD_HPP
#define PIPC_SD_LISTENERTHREAD_HPP

namespace pipc
{
namespace sd
{
/**
 * @brief Listener thread used as an entry in the SdThreadPool.
 */
class ListenerThread
{
public:
    /** @brief The listener command that can be executed. */
    using Command = utils::Command<void(utils::Placeholder&)>;

    enum class State : uint8_t
    {
        /** @brief Available. */
        kIdle = 0,
        /** @brief Running and listening */
        kBusy,
        /** @brief Pending stop to be executed. */
        kStop
    };

    /** @brief Start the listener thread.
     *
     * @param setCustomName Optional paramater set to true in case a custom name is wanted for the thread.
     */
    void start(bool setCustomName = false)
    {
        int result = pthread_create(&thread_, NULL, *listen, this);
        if (result == 0)
        {
            started_ = true;
            if (setCustomName)
            {
                int setnameResult = pthread_setname_np(thread_, "ara_com_conn_th");
                if (setnameResult != 0)
                {
                    utils::ErrorHandler::Error(utils::ErrorType::kPosix, "pthread_setname_np in ListenerThread::start");
                }
            }
        }
        else
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kPosix,
                                               "pthread_create in ListenerThread::create",
                                               utils::ErrnoToReturnCode(result));
        }
    }

    /** @brief Stop the listener thread. */
    void stop()
    {
        auto state = state_.load(std::memory_order_acquire);
        // check if the thread was started
        if (started_)
        {
            // The listener threads are stopped at SD Runtime shutdown.
            // The started threads can be in one of this 2 state:
            // kBusy - they had executed a listener command until the Runtime stopped the corresponding Listener.
            // kIdle - they are still waiting to execute a listener command, so they need to be signaled to stop waiting.
            if (state == State::kIdle)
            {
                signal.post();
            }
            int result = pthread_join(thread_, NULL);
            if (result == 0)
            {
                state_.store(State::kStop, std::memory_order_relaxed);
                started_ = false;
            }
            else
            {
                utils::ErrorHandler::CriticalError(utils::ErrorType::kPosix,
                                                   "pthread_join in ListenerThread::stop",
                                                   utils::ErrnoToReturnCode(result));
            }
        }
    }

    /** @brief The start routine for the thread.
     *
     * The listener thread starts execution by invoking this function. It will wait on the semaphore until is signaled
     * to execute the listener command.
     *
     */
    // clang-format off
    // coverity[autosar_cpp14_a8_4_10_violation] Using pointer because of the void type of variable ptr, ptr can not be NULL
    static void *listen(void *ptr)
    // clang-format on
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The listen() function is used as start_routine() in the pthread_create(), so it must respect the format, taking
        as input parameter a void ptr. The pthread_create() is called inside a ListenerThread object, listen() is
        provided as the start_routine(), and the address of the ListenerThread is passed as the argument of the
        start_routine(). The listen() function will always receive as argument an address of a ListenerThread object.
        */
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The void pointer is converted into a pointer of ListenerThread. See rationale.", true) */
        // clang-format on
        ListenerThread* obj = reinterpret_cast<ListenerThread*>(ptr);
        obj->signal.wait();
        if (obj->state_ == State::kBusy)
        {
            obj->listen_();
        }
        return ptr;
    }

    /** @brief Set the thread to execute the provided command.
     *
     * An atomic check will be done to see if the thread is available to execute the provided command.
     *
     * @return true If the thread was available, false otherwise.
     */
    bool startListening(Command command)
    {
        State expected = State::kIdle;
        if (!state_.compare_exchange_strong(expected, State::kBusy))
        {
            // This thread is already busy
            return false;
        }

        // We have reserved this slot
        if (!started_)
        {
            // Start thread if not already started and mark it with the custom name.
            start(true);
        }
        listen_.set(command);
        signal.post();
        return true;
    }

    /** @brief Method to check if the thread is started_ */
    bool isStarted()
    {
        return started_;
    }

private:
    /** @brief The thread for listening. */
    pthread_t thread_{};

    /** @brief The semaphore to signal the start of the listening*/
    utils::FastSemaphore signal{0};

    /** @brief Current state of the listener thread. */
    std::atomic<State> state_{State::kIdle};

    /** @brief Listen command to be executed by the listener thread. */
    Command listen_{};

    /** @brief Flag set to true if the thread is started */
    std::atomic<bool> started_{false};
};

} // namespace sd
} // namespace pipc

#endif // PIPC_SD_LISTENERTHREAD_HPP
