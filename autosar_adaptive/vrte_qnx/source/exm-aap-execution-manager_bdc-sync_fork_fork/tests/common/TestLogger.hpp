//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      FileSync.hpp
/// @brief     Declaration/Definition of FileSync
/// @author    Arnaud Riess
//====================================================================================
#ifndef TESTLOGGER_HPP_
#define TESTLOGGER_HPP_

#include "log/ILog.hpp"
#include <stdarg.h>
#include <stdio.h>

#include "mocks/Mock_ILogStaticDataAccessor.hpp"
#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"

class TestLogger : public exm::log::ILog
{
public:
    void Log(const exm::Severity severity, const exm::log::MessageString& message)
    {
        if(!log_stop_flg)
            printf("severity=%d, message='%s'\n", static_cast<int>(severity), message.AsStr());
    }

    exm::StdReturnType Lock()
    {
        if (lock_fails)
            return exm::StdReturnType::FATAL_ERROR;
        return exm::StdReturnType::OK;
    }

    exm::StdReturnType Unlock()
    {
        if (unlock_fails)
            return exm::StdReturnType::FATAL_ERROR;
        return exm::StdReturnType::OK;
    }

    void LogStop()
    {
        log_stop_flg = true;
    }

    void resetLock()
    {
        lock_fails = false;
        unlock_fails = false;
    }
    void LockFails()
    {
        lock_fails = true;
    }
    void UnlockFails()
    {
        unlock_fails = true;
    }

private:
    bool lock_fails = false;
    bool unlock_fails = false;
    bool log_stop_flg = false;
};

extern TestLogger logger;

#endif // TESTLOGGER_HPP_
