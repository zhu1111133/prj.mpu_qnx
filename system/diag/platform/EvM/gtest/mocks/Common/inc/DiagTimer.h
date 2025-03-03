#ifndef _DIAG_TIMER_H_
#define _DIAG_TIMER_H_

#include <cstdint>
#include <chrono>
#include <functional>
#include <thread>
#include <memory>

namespace Diag
{

enum TimerType : uint8_t
{
    TIMER_TYPE_ONCE = 0,
    TIMER_TYPE_INFINITY
};

using Action = std::function<void()>;

class DiagTimer
{
public:
    using SteadyClock = std::chrono::time_point<std::chrono::steady_clock>;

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
    bool mbStart = false;
    std::unique_ptr<std::thread> mpThread = nullptr;
};

}   // end of namespace Diag

#endif // _DIAG_TIMER_H_
