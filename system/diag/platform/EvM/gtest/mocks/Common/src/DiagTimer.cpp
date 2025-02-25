#include "DiagTimer.h"
#include <iostream>

using Diag::DiagTimer;

DiagTimer::DiagTimer()
: mAction(nullptr)
, mInterval(10u)
, mStartTime(std::chrono::steady_clock::now())
, mType(TimerType::TIMER_TYPE_ONCE)
{

};

DiagTimer::DiagTimer(uint32_t interval, Action action, TimerType type)
: mAction(action)
, mInterval(interval)
, mStartTime(std::chrono::steady_clock::now())
, mType(type)
{

}

DiagTimer::~DiagTimer()
{
    stop();
}

void DiagTimer::start()
{
    if(nullptr == mpThread)
    {
        mbStart = true;
        auto Runable = [this]()
        {
            this->run();
        };
        mpThread = std::unique_ptr<std::thread>(new std::thread(Runable));
        mpThread->detach();

    }
    else
    {
        // ! leave error log: the timer is running
    }
}

void DiagTimer::start(uint32_t interval, Action action, TimerType type)
{
    if(nullptr != mpThread)
    {
        // ! leave error log: the timer is running
        return;
    }
    mInterval = interval;
    mAction = action;
    mType = type;
    mbStart = true;
    auto Runable = [this]()
    {
        this->run();
    };
    mpThread = std::unique_ptr<std::thread>(new std::thread(Runable));
    mpThread->detach();
}

void DiagTimer::stop()
{
    mbStart = false;
    if(mpThread)
    {
        mpThread = nullptr;
    }
}

void DiagTimer::run()
{
    while(mbStart)
    {
        // 10ms loop
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        auto diff =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - mStartTime
        );

        uint32_t interval = static_cast<uint32_t>(diff.count());
        if(interval >= mInterval)
        {
            if(mAction)
            {
                mAction();
                mStartTime = std::chrono::steady_clock::now();
            }

            if(mType == TimerType::TIMER_TYPE_ONCE)
            {
                break;
            }
        }
    }
}