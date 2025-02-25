#ifndef INCLUDE_SIGTERM_WATCHDOG_HPP_
#define INCLUDE_SIGTERM_WATCHDOG_HPP_
#include <sys/types.h>
#include <csignal>

#include <CBaseWatchDogBase.h>

#include "log/log.hpp"

class SigTermWatchDog : public CBaseWatchDogBase
{
public:
    SigTermWatchDog()
    : CBaseWatchDogBase() {}
    
    ~SigTermWatchDog() = default;
protected:
    virtual void on_bark() override
    {
        Log_Info(wdg::Logger::log()) << "on_bark() triggered!!!";
        stop();

        kill(getpid(), SIGTERM);
    }
};

#endif /* INCLUDE_SIGTERM_WATCHDOG_HPP_ */