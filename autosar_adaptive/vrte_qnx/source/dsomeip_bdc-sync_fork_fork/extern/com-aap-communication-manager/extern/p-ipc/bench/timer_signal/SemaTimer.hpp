#ifndef SEMA_TIMER_HPP
#define SEMA_TIMER_HPP

#include "ClockTimer.hpp"
#include "pipc/utils/Semaphore.hpp"

#include <iostream>
#include <time.h>

enum class SemaTimerState
{
    kReady = 0,
    kArmed,
    kRunning
};

/**
 * @brief A timer implementation with a semaphore.
 *
 * A thread waits on the semaphore of the timer to wake up itself for arming.
 * By arming the timer, the thread wakes up and sets nanosleep to the desired
 * sleep value.
 *
 * @remark
 * Current restrictions:
 * - Once the timer is armed, it cannot be undone
 */
class SemaTimer
{
public:
    using State = SemaTimerState;
    SemaTimer() : sema_(0, 0), state_(State::kReady)
    {
    }

    /** @brief Arm a timer .*/
    bool arm(long sec, long nsec)
    {
        if (state_ == State::kRunning)
        {
            printf("SemaTimer: Try to arm, but already running.\n");
            return false;
        }
        // Calculate the abs time of the wakeup
        clock_gettime(CLOCK_REALTIME, &req_);
        req_.tv_sec += sec;
        req_.tv_nsec += nsec;
        if (req_.tv_nsec >= 1000000000)
        {
            req_.tv_sec += 1;
            req_.tv_nsec -= 1000000000;
        }
        state_ = State::kArmed;
        sema_.post();
        return true;
    }

    /** @brief Wait for the timer to be armed. */
    bool wait()
    {
        if (state_ == State::kRunning)
        {
            printf("SemaTimer: Internal error.\n");
            return false;
        }
        sema_.wait();

        if (!(state_ == State::kArmed))
        {
            printf("SemaTimer: Internal error.\n");
            return false;
        }
        state_ = State::kRunning;

        int ret;
        do
        {
            ret = clock_nanosleep(CLOCK_REALTIME, TIMER_ABSTIME, &req_, nullptr);
        } while (ret != 0);

        state_ = State::kReady;
        return true;
    }

private:
    /** @brief Underlying semaphore. */
    utils::Semaphore sema_;
    /** @brief Current state. */
    SemaTimerState state_;
    /** @brief Time of the arm call. */
    timespec req_;
};

#endif // SEMA_TIMER_HPP
