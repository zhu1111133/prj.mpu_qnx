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

/// @file        IExecInfo.hpp
/// @brief       interface between EXE and PRD
/// @author

#ifndef _PRD_IEXECINFO_HPP_
#define _PRD_IEXECINFO_HPP_

#include <sys/types.h>

#include "utils/AppInstId.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/Mutex.hpp"

namespace exm
{
namespace prd
{
/// @brief interface between EXE and PRD
class IExecInfo
{
public:
    /// @brief destructor
    virtual ~IExecInfo() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IExecInfo() = default;
    IExecInfo(const IExecInfo&) = delete;
    IExecInfo(IExecInfo&&) = delete;
    IExecInfo& operator=(const IExecInfo&) = delete;
    IExecInfo& operator=(IExecInfo&&) = delete;

    /// @brief Setting the PID of a process involves spawning it first and then
    /// setting the PID afterwards. However that operation is not atomic
    /// usually, so a mutex is provided to atomically spawn a process and then
    /// set the PID afterwards as one atomic unit.
    /// @return The Mutex to use when spawning a process and setting its PID.
    virtual utils::Mutex& getMutex() = 0;

    /// @brief get app id by pid_t
    /// @param[in]  pid posix pid
    /// @return Application ID
    virtual AppInstId getAppId(pid_t pid) = 0;

    /// @brief get pid_t from appId
    /// @param[in] appId application id
    /// @param[out] pid buffer to store the posix pid
    /// @return StdReturnType:  OK            --> the pid was successfully retrieved for this appId
    ///                         INVALID_STATE --> the pid was invalidated for this appId
    ///                         other values  --> it was not possible to retrieve the pid
    virtual StdReturnType getPid(AppInstId appId, pid_t& pid) = 0;

    /// @brief set the posix pid
    /// @warning You need to lock the mutex to prevent race conditions.
    /// @param[in] appId application id
    /// @param[in]  pid posix pid
    /// @return StdReturnType
    virtual StdReturnType setPidUnsafe(AppInstId appId, pid_t pid) = 0;

    /// @brief      invalidate the posix pid for application id
    /// @param[in] appId application id
    /// @return StdReturnType
    virtual StdReturnType resetPid(AppInstId appId) = 0;
};

} // namespace prd
} // namespace exm

#endif
