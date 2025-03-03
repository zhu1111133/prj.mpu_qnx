#ifndef _DIAG_TIMER_H_
#define _DIAG_TIMER_H_

#include <cstdint>
#include <chrono>
#include <functional>
#include <thread>

static const uint32_t DIAG_TIMER_MIN_INTERVAL = 10u;
enum TimerType : uint8_t
{
    TIMER_TYPE_ONCE = 0,
    TIMER_TYPE_INFINITY
};

using Action = std::function<void()>;

class DiagTimer
{
    using SteadyClock = std::chrono::time_point<std::chrono::steady_clock>;
public:
    DiagTimer();
    DiagTimer(uint32_t interval, Action action, TimerType type = TimerType::TIMER_TYPE_ONCE);
    DiagTimer(DiagTimer&) = delete;
    DiagTimer& operator=(DiagTimer&) = delete;
    ~DiagTimer();
    void start();
    void start(uint32_t interval, Action action, TimerType type = TimerType::TIMER_TYPE_ONCE);
    void stop();
private:
    void run();
    Action mAction;
    uint32_t mInterval;
    SteadyClock mStartTime;
    TimerType mType;
    bool mbStart;
    std::unique_ptr<std::thread> mpThread;
};

#endif // _DIAG_TIMER_H_
