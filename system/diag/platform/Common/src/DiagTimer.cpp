#include "DiagTimer.h"
#include <iostream>

using Diag::DiagTimer;

DiagTimer::DiagTimer()
: mAction{nullptr}
, mInterval{DIAG_TIMER_MIN_INTERVAL}
, mStartTime{std::chrono::steady_clock::now()}
, mType{TimerType::TIMER_TYPE_ONCE}
{

};

DiagTimer::DiagTimer(uint32_t interval, Action action, TimerType type)  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
: mAction{std::move(action)}
, mInterval{interval}
, mStartTime{std::chrono::steady_clock::now()}
, mType{type}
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
        auto Runable = [this]()     /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            std::ignore = pthread_setname_np(pthread_self(), "DiagTimer");
            this->run();
        };
        mpThread = std::make_unique<std::thread>(Runable);
        mpThread->detach();

    }
    else
    {
        // ! leave error log: the timer is running
    }
}

void DiagTimer::start(uint32_t interval, Action action, TimerType type) /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    if(nullptr != mpThread)
    {
        // ! leave error log: the timer is running
        return;
    }
    mInterval = interval;
    mAction = std::move(action);
    mType = type;
    mbStart = true;
    auto Runable = [this]()     /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
    {
        std::ignore = pthread_setname_np(pthread_self(), "DiagTimer");
        this->run();
    };
    mpThread = std::make_unique<std::thread>(Runable);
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
        std::this_thread::sleep_for(std::chrono::milliseconds(DIAG_TIMER_MIN_INTERVAL));

        const auto diff =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - mStartTime
        );

        const uint32_t interval = static_cast<uint32_t>(diff.count());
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
