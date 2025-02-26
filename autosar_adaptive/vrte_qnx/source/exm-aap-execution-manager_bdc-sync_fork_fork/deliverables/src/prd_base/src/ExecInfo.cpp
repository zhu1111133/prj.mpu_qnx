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
//
/// @file   ExecInfo.hpp
/// @brief  Definition of ExecInfo class
//====================================================================================

#include "prd_base/ExecInfo.hpp"
#include "utils/MutexGuard.hpp"
#include "log/Debug.hpp"
#include "ara/core/string.h"
#include "log/ILog.hpp"

namespace exm
{
namespace prd
{

ExecInfo::PidPrv::PidPrv() : AppContainerElement(), posix_pid(0), isValid(false), appid(AppInstId::INVALID) {}

utils::Mutex& ExecInfo::getMutex()
{
    return this->mutex;
}

AppInstId ExecInfo::getAppId(pid_t const pid)
{
    LOCK(mutex, "Failed acquiring the mutex for getting the app id of a process.", AppInstId::INVALID);

    PidPrv* pidprv = nullptr;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    pid_t p = 0;
    for (uint32_t i = 0U; i < MAX_PROCESSES; i++)
    {
        if (StdReturnType::OK == appContainer.GetElement(i, &pidprv))
        {
// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover true state as when GetElement returns OK and pidprv can never be nullptr>
            #    pragma CTC SKIP
            #endif
            // clang-format on

            if (pidprv == nullptr) // Not covered: When GetElement returns OK, pidprv can never be nullptr.
            {
                break; // Not covered: When GetElement returns OK, pidprv can never be nullptr.
            }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif

// clang-format off
            #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
            /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
            #    pragma CTC ANNOTATION <UT can not cover false state as getPidPrv cannot be forced to fail. Uncovered route is reviewed that it matches design>
            #    pragma CTC SKIP
            #endif
            // clang-format on

            if (StdReturnType::OK == pidprv->getPidPrv(p))
            {
                if (pid == p)
                {
                    return pidprv->getAppIdPrv();
                }
            }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif
        }
        else
        {
            break;
        }
    }

    return AppInstId::INVALID;
}

StdReturnType ExecInfo::getPid(AppInstId const appId, pid_t& pid)
{
    if (AppInstId::INVALID == appId)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    LOCK(mutex, "Failed acquiring the mutex for getting the pid of a process.", StdReturnType::GENERAL_ERROR);

    PidPrv* pidprv = nullptr;
    if (StdReturnType::OK != appContainer.Get(appId, &pidprv))
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "ExecInfo::getPid() - not able to get the appId %ld container", static_cast<int32_t>(appId)));

        log::Log(exm::Severity::ERROR, log_message.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }
    else if (nullptr == pidprv)
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "ExecInfo::getPid() - not able to find the appId %ld container", static_cast<int32_t>(appId)));

        log::Log(exm::Severity::ERROR, log_message.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        // Nothing to do
    }

    return pidprv->getPidPrv(pid);
}

StdReturnType ExecInfo::setPidUnsafe(AppInstId const appId, pid_t const pid)
{
    if (AppInstId::INVALID == appId)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    PidPrv* pidprv = nullptr;
    if (StdReturnType::OK != appContainer.GetOrCreate(appId, &pidprv))
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else if (nullptr == pidprv)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        // Nothing to do
    }

    pidprv->setPid(pid);

    return StdReturnType::OK;
}

StdReturnType ExecInfo::resetPid(AppInstId const appId)
{
    if (AppInstId::INVALID == appId)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    LOCK(mutex, "Failed acquiring the mutex for resetting the pid of a process.", StdReturnType::GENERAL_ERROR);

    PidPrv* pidprv = nullptr;
    if (StdReturnType::OK != appContainer.Get(appId, &pidprv))
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else if (nullptr == pidprv)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        // Nothing to do
    }

    pidprv->resetPidPrv();

    return StdReturnType::OK;
}

} // namespace prd
} // namespace exm
