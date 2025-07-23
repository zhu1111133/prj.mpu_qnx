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
/// @file      TestLogger.hpp
/// @brief     Declaration/Definition of TestLogger
/// @author    Cristian Filip
//====================================================================================
#ifndef TESTLOGGER_HPP_
#define TESTLOGGER_HPP_

#include "log/ILog.hpp"
#include <stdarg.h>
#include <stdio.h>

#include "../../common/mocks/Mock_ILogStaticDataAccessor.hpp"
#include "../../common/mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"

class TestLogger : public exm::log::ILog
{
public:
    void Log(const exm::Severity severity, const exm::log::MessageString& message)
    {
        if(!log_stop_flg)
        {
            std::cout.width(10);
            switch (severity)
            {
                case exm::Severity::CT_DEBUG:
                {
                    std::cout << std::left << "[CT-DEBUG]";
                    break;
                }

                case exm::Severity::DEBUG:
                {
                    std::cout << std::left << "[DEBUG]";
                    break;
                }

                case exm::Severity::INFO:
                {
                    std::cout << std::left << "[INFO]";
                    break;
                }

                case exm::Severity::WARN:
                {
                    std::cout << std::left << "[WARN]";
                    break;
                }

                case exm::Severity::ERROR:
                default:
                {
                    std::cout << std::left << "[ERROR]";
                    break;
                }
            }
            std::cout << " - " << message.AsStr() << "\n";
        }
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
