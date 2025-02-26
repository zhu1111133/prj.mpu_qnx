//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FileSync.hpp
/// @brief     Declaration/Definition of FileSync
/// @author    Arnaud Riess
//=============================================================================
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
        printf("severity=%d, message='%s'\n", static_cast<int>(severity), message.AsStr());
    }

    exm::StdReturnType Lock()
    {
        if(lock_fails)
            return exm::StdReturnType::FATAL_ERROR;
        return exm::StdReturnType::OK;
    }

    exm::StdReturnType Unlock()
    {
        if(unlock_fails)
            return exm::StdReturnType::FATAL_ERROR;
        return exm::StdReturnType::OK;
    }

    void resetLock() {lock_fails=false; unlock_fails=false;}
    void LockFails() {lock_fails=true;}
    void UnlockFails() {unlock_fails=true;}

private:
    bool lock_fails = false;
    bool unlock_fails = false;
};

extern TestLogger logger;

#endif // TESTLOGGER_HPP_
