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

#ifndef PIPC_SA_UTILS_LISTENERTHREAD_HPP
#define PIPC_SA_UTILS_LISTENERTHREAD_HPP

#include "Command.hpp"
#include "ErrnoToReturnCode.hpp"
#include "ErrorHandler.hpp"
#include "FastSemaphore.hpp"
#include "Optional.hpp"
#include "Placeholder.hpp"

#include <thread>

namespace pipc_sa
{
namespace utils
{
/**
 * @brief Listener thread used as an entry in the ThreadPool.
 */
class ListenerThread
{
public:
    /** @brief The listener command that can be executed. */
    using ListenerCommand = Command<void(Placeholder&)>;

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
                    ErrorHandler::Error(ErrorType::kPosix, "pthread_setname_np in ListenerThread::start");
                }
            }
        }
        else
        {
            ErrorHandler::CriticalError(ErrorType::kPosix,
                                        "pthread_create in ListenerThread::create",
                                        ErrnoToReturnCode(result));
        }
    }

    /** @brief Stop the listener thread. */
    void stop()
    {
        // check if the thread was started
        if (started_)
        {
            signal.post();
            int result = pthread_join(thread_, NULL);
            if (result == 0)
            {
                state_.store(State::kStop, std::memory_order_relaxed);
                started_ = false;
            }
            else
            {
                ErrorHandler::CriticalError(ErrorType::kPosix,
                                            "pthread_join in ListenerThread::stop",
                                            ErrnoToReturnCode(result));
            }
        }
    }

    /** @brief The start routine for the thread.
     *
     * The listener thread starts execution by invoking this function. It will wait on the semaphore until is signaled
     * to execute the listener command. When the listener command finishes, it will continue to wait until another
     * command arrives or the listener is signaled to stop.
     */

    // coverity[autosar_cpp14_a8_4_10_violation] Using pointer because of the void type of variable ptr, ptr can not be NULL
    static void* listen(void* ptr)
    {
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The listen() function is used as start_routine() in the pthread_create(), so it must respect the format, taking
        as input parameter a void ptr. The pthread_create() is called inside a ListenerThread object, listen() is
        provided as the start_routine(), and the address of the ListenerThread is passed as the argument of the
        start_routine(). The listen() function will always receive as argument an address of a ListenerThread object.
        */

        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "The void pointer is converted into a pointer of ListenerThread. See rationale.", true)
        ListenerThread* obj = reinterpret_cast<ListenerThread*>(ptr);
        obj->signal.wait();

        while (obj->state_ == State::kBusy)
        {
            obj->listen_();
            obj->state_.store(State::kIdle, std::memory_order_relaxed);
            obj->signal.wait();
        }

        return ptr;
    }

    /** @brief Set the thread to execute the provided command.
     *
     * An atomic check will be done to see if the thread is available to execute the provided command.
     *
     * @return true If the thread was available, false otherwise.
     */
    bool startListening(ListenerCommand command, bool setCustomName = true)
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
            start(setCustomName);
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
    FastSemaphore signal{0};

    /** @brief Current state of the listener thread. */
    std::atomic<State> state_{State::kIdle};

    /** @brief Listen command to be executed by the listener thread. */
    ListenerCommand listen_{};

    /** @brief Flag set to true if the thread is started */
    std::atomic<bool> started_{false};
};

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_LISTENERTHREAD_HPP
