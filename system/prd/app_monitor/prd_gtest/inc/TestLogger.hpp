#ifndef TESTLOGGER_HPP_
#define TESTLOGGER_HPP_

#include <cstdarg>
#include <cstdio>
#include "log/Log.hpp"

class TestLogger
{
public:
    void Log(const prd::Severity severity, const std::string& message)
    {
        printf("severity=%d, message='%s'\n", static_cast<int>(severity), message.c_str());
    }

    bool  lock()
    {
        if(lock_fails)
            return false;
        return true;
    }

    bool  unlock()
    {
        if(unlock_fails)
            return false;
        return true;
    }

    void resetlock() {lock_fails=false; unlock_fails=false;}
    void lockFails() {lock_fails=true;}
    void unlockFails() {unlock_fails=true;}

private:
    bool lock_fails = false;
    bool unlock_fails = false;
};

extern TestLogger logger;

#endif // TESTLOGGER_HPP_
