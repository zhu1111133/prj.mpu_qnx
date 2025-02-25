#ifndef INCLUDE_PRINT_WATCHDOG_HPP_
#define INCLUDE_PRINT_WATCHDOG_HPP_

#include <CBaseWatchDogBase.h>

#include "log/log.hpp"

class PrintWatchDog : public CBaseWatchDogBase
{
public:
    PrintWatchDog()
    : CBaseWatchDogBase() {}
    
    ~PrintWatchDog() = default;
protected:
    virtual void on_bark() override
    {
        Log_Info(wdg::Logger::log()) << "on_bark() triggered!!!";
        stop();
    }
};

#endif /* INCLUDE_PRINT_WATCHDOG_HPP_ */