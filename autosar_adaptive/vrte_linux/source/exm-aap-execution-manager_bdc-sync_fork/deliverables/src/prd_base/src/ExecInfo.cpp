//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   ExecInfo.hpp
/// @brief  Definition of ExecInfo class
//=============================================================================

#include "prd_base/ExecInfo.hpp"
#include "utils/MutexGuard.hpp"
#include "log/Debug.hpp"

namespace exm
{
namespace prd
{

ExecInfo::PidPrv::PidPrv()
    : AppContainerElement(), posix_pid(0), isValid(false), appid(AppInstId::INVALID)
{
}

utils::Mutex& ExecInfo::getMutex() { return this->mutex; }

AppInstId ExecInfo::getAppId(pid_t const pid)
{
    LOCK(
        mutex,
        "Failed acquiring the mutex for getting the app id of a process.",
        AppInstId::INVALID);

    PidPrv* pidprv = nullptr;
    pid_t p = 0;
    for (uint32_t i = 0U; i < MAX_PROCESSES; i++)
    {
        if( StdReturnType::OK == appContainer.GetElement(i, &pidprv) )
        {
            if(pidprv == nullptr) // Not covered: When GetElement returns OK, pidprv can never be nullptr.
            {
                break; // Not covered: When GetElement returns OK, pidprv can never be nullptr.
            }

            if (StdReturnType::OK == pidprv->getPidPrv(p))
            {
                if (pid == p)
                {
                    return pidprv->getAppIdPrv();
                }
            }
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

    LOCK(
        mutex,
        "Failed acquiring the mutex for getting the pid of a process.",
        StdReturnType::GENERAL_ERROR);

    PidPrv* pidprv = nullptr;
    if (StdReturnType::OK != appContainer.Get(appId, &pidprv))
    {
        log::Log(exm::Severity::ERROR, "ExecInfo::getPid() - not able to get the appId %d container", static_cast<int32_t>(appId));
        return StdReturnType::GENERAL_ERROR;
    }
    else if (nullptr == pidprv)
    {
        log::Log(exm::Severity::ERROR, "ExecInfo::getPid() - not able to find the appId %d container", static_cast<int32_t>(appId));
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

    LOCK(
        mutex,
        "Failed acquiring the mutex for resetting the pid of a process.",
        StdReturnType::GENERAL_ERROR);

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
