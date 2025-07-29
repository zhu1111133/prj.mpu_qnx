#ifndef TIMER_HPP
#define TIMER_HPP

#include <iostream>
#include <signal.h>
#include <thread>
#include <time.h>
#include <unistd.h>

#if defined(__linux__)
#    include <sys/syscall.h>
#    ifndef SYS_gettid
#        error "SYS_gettid unavailable on this system"
#    endif
#    define gettid() ((pid_t)syscall(SYS_gettid))
#elif defined(__QNX__)
#endif // __linux__

#if defined(__QNX__)
// gettid()
#    include <process.h>
// Other adapters for Linux->QNX naming
//
#    define sigevent_t sigevent
#endif // __QNX__

/**
 * @brief Wrapper for a posix timer.
 *
 * Currently restricted to create a timer, which will invoke a signal
 * handler in the calling thread.
 */
class Timer
{
public:
    void create(int signo, void (*handler)(int), bool same_thread = false)
    {
        // Create the timer on the given signo
        sigevent_t sigev;
        // We don't care which thread gets the signal
        if (!same_thread)
        {
            sigev.sigev_notify = SIGEV_SIGNAL;
        }
#if defined(__linux__)
        // Run the signal handler in the same thread where the timer was created.
        else
        {
            sigev.sigev_notify   = SIGEV_THREAD_ID;
            sigev._sigev_un._tid = gettid();
        }
// TODO: If we want to execute handler code in a specific thread,
// we need to make sure this is running as expected for both Linux & QNX
#elif defined(__QNX__)
        // Run the signal handler in the same thread where the timer was started.
        else
        {
            sigev.sigev_notify = SIGEV_SIGNAL_THREAD;
        }
#else
#    error "FIX ME: Missing piece of code for timer handling"
#endif // __linux__

        sigev.sigev_signo           = signo;
        sigev.sigev_value.sival_ptr = &timer_;
        auto ret                    = timer_create(CLOCK_REALTIME, &sigev, &timer_);
        if (ret == -1)
        {
            error("Timer: timer_create");
        }

        // Define the sigaction for it
        struct sigaction sa;
        sa.sa_flags   = SA_SIGINFO;
        sa.sa_handler = handler;
        if (sigaction(signo, &sa, NULL) == -1)
        {
            error("Timer: sigaction");
        }
    }

    void arm(long sec, long nsec)
    {
        itimerspec its{};
        its.it_value.tv_sec  = sec;
        its.it_value.tv_nsec = nsec;
        if (timer_settime(timer_, 0, &its, NULL) == -1)
        {
            error("Timer: timer_settime");
        }
    }

    pid_t getTid()
    {
        return tid_;
    }

    void remove()
    {
        if (timer_delete(timer_) == -1)
        {
            error("Timer: timer_delete");
        }
    }

    ~Timer()
    {
        // std::cout << "Destructing..." << std::endl;
        remove();
    }

private:
    static void error(const char* msg)
    {
        do
        {
            perror(msg);
            exit(EXIT_FAILURE);
        } while (0);
    }

    timer_t timer_;
    pid_t tid_;
};

#endif // TIMER_HPP