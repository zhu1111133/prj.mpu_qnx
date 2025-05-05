#ifndef DIAG_TIMER_H
#define DIAG_TIMER_H

#include <cstdint>
#include <chrono>
#include <functional>
#include <thread>

namespace Diag
{

static constexpr uint32_t DIAG_TIMER_MIN_INTERVAL = 10u;
enum class TimerType : uint8_t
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
    DiagTimer(const DiagTimer&) = delete;
    DiagTimer& operator=(const DiagTimer&) = delete;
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
    bool mbStart{false};
    std::unique_ptr<std::thread> mpThread{nullptr};
};

}   // end of namespace Diag

#endif // DIAG_TIMER_H
