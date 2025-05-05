/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
/// @file         diag_timer.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       WVY1SZH
/// ==============================================================================
#ifndef VIO_DRIVER_DIAG_TIMER_HPP
#define VIO_DRIVER_DIAG_TIMER_HPP

#include <functional>
#include <chrono>
#include <thread>
#include <atomic>
#include <memory>
#include <mutex>
#include <condition_variable>

#define TIMESPEC_TO_US(ts) (((unsigned long)(ts).tv_sec * 1000000) + ((unsigned long)(ts).tv_nsec / 1000))


class DiagTimer
{
public:
    DiagTimer(): _expired(true), _try_to_expire(false)
    {}

    DiagTimer(const DiagTimer& timer)
    {
        _expired = timer._expired.load();
        _try_to_expire = timer._try_to_expire.load();
    }

    ~DiagTimer()
    {
        stop();
    }

    /* This method will run the last loop after stop, because the main thread call the stop and continue to do other thing immediately
    void start(int interval, std::function<void()> task)
    {
        // is started, do not start again
        if (_expired == false)
            return;

        // start async timer, launch thread and wait in that thread
        _expired = false;
        std::thread([this, interval, task]() {
        while (!_expired)
        {
            // sleep every interval and do the task again and again until times up
            std::this_thread::sleep_for(std::chrono::milliseconds(interval));
            task();
        }

        }).detach();
    }
    */

    void start(int interval, std::function<void()> task)
    {
        // is started, do not start again
        if (_expired == false)
            return;

        // start async timer, launch thread and wait in that thread
        _expired = false;
        std::thread([this, interval, task]() {
        while (!_try_to_expire)
        {
            // sleep every interval and do the task again and again until times up
            std::this_thread::sleep_for(std::chrono::milliseconds(interval));
            task();
        }

        {
            // timer be stopped, update the condition variable expired and wake main thread
            std::lock_guard<std::mutex> locker(_mutex);
            _expired = true;
            _expired_cond.notify_one();
        }

        }).detach();
    }

    void startOnce(int delay, std::function<void()> task)
    {
        std::thread([delay, task]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
        task();
        }).detach();
    }

    /* This method will run the last loop after stop, because the main thread call the stop and continue to do other thing immediately
    void stop()
    {
        // do not stop again
        if (_expired)
            return;
        _expired = true;
    }
    */

    void stop()
    {
        // do not stop again
        if (_expired)
            return;

        if (_try_to_expire)
            return;

        // wait until timer
        _try_to_expire = true; // change this bool value to make timer while loop stop
        {
            std::unique_lock<std::mutex> locker(_mutex);
            _expired_cond.wait(locker, [this] {return _expired == true; });

            // reset the timer
            if (_expired == true)
                _try_to_expire = false;
        }
    }

private:
 std::atomic<bool> _expired; // timer stopped status
 std::atomic<bool> _try_to_expire; // timer is in stop process
 std::mutex _mutex;
 std::condition_variable _expired_cond;
};

class Debounce {
public:
    Debounce(int debounceDelay) : debounceDelay(debounceDelay), lastTime() {}

    // Call this method to check if the event has occurred and debounce
    bool check(bool eventTriggered) {
        auto currentTime = std::chrono::high_resolution_clock::now();
        auto durationSinceLast = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastTime).count();

        if (eventTriggered && durationSinceLast >= debounceDelay) {
            lastTime = currentTime;
            return true;  // Event triggered and debounced
        }

        return false;  // Ignore the event
    }

private:
    int debounceDelay;  // in milliseconds
    std::chrono::high_resolution_clock::time_point lastTime;  // Last event time
};


#endif // VIO_DRIVER_DIAG_TIMER_HPP