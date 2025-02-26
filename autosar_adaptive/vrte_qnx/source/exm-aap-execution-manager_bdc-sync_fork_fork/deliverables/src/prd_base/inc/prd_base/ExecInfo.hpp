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

#ifndef _PRD_EXECINFO_HPP_
#define _PRD_EXECINFO_HPP_

#include "prd_base/IExecInfo.hpp"
#include "prd_base/ProcessDriverConfig.hpp"
#include "utils/AppContainer.hpp"

namespace exm
{
namespace prd
{

/// @brief implements the interface IExecInfo
///
/// provides the application id for a posix pid.
/// The application needs to be started by ExM.

class ExecInfo : public IExecInfo
{
public:
    ExecInfo() : IExecInfo(), appContainer(), mutex() {}
    ~ExecInfo() override = default; // Not covered: Only the deleting destructor is not covered. We don't use the heap.

    /// @brief No copy constructor needed.
    ExecInfo(const ExecInfo&) = delete;

    /// @brief No copy assignment operator needed.
    ExecInfo& operator=(const ExecInfo&) = delete;

    // rule of five
    ExecInfo(ExecInfo&&) = delete;
    ExecInfo& operator=(ExecInfo&&) = delete;

    /// @brief Setting the PID of a process involves spawning it first and then
    /// setting the PID afterwards. However that operation is not atomic
    /// usually, so a mutex is provided to atomically spawn a process and then
    /// set the PID afterwards as one atomic unit.
    /// @return The Mutex to use when spawning a process and setting its PID.
    utils::Mutex& getMutex() override;

    /// @brief provides the application id for a posix pid
    /// @param[in] pid posix pid
    /// @return application instance id
    AppInstId getAppId(pid_t pid) override;

    /// @brief provides the posix pid for application id
    /// @param[in] appId application id
    /// @param[out] pid posix process identifier
    /// @return StdReturnType:  OK            --> the pid was successfully retrieved
    ///                         INVALID_STATE --> the pid was invalidated
    ///                         other values  --> it was not possible to retrieve the pid
    StdReturnType getPid(AppInstId appId, pid_t& pid) override;

    /// @brief      set the posix pid for application id
    /// @warning    You need to lock the mutex to prevent race conditions.
    /// @param[in]  appId application id
    /// @param[in]  pid posix pid
    /// @return     return OK for success otherwise an error value
    StdReturnType setPidUnsafe(AppInstId appId, pid_t pid) override;

    /// @brief      invalidate the posix pid for application id
    /// @param[in]  appId application id
    /// @return     return OK for success otherwise an error value
    StdReturnType resetPid(AppInstId appId) override;

private:
    /// @brief process id type private to ExecInfo
    class PidPrv : public utils::AppContainerElement
    {
    public:
        /// @brief constructor
        PidPrv();

        /// @brief destructor
        ~PidPrv() override = default;

        /// @brief No copy constructor needed.
        PidPrv(const PidPrv&) = delete;

        /// @brief No copy assignment operator needed.
        PidPrv& operator=(const PidPrv&) = delete;

        // rule of five
        PidPrv(PidPrv&&) = delete;
        PidPrv& operator=(PidPrv&&) = delete;

        /// @brief set the posix pid
        /// @param[in] pid posix pid
        void setPid(pid_t pid)
        {
            posix_pid = pid;
            isValid = true;
        }

        /// @brief get the posix pid
        /// @param[out] pid buffer to store the posix pid
        /// @return StdReturnType:  OK            --> the pid was successfully retrieved
        ///                         INVALID_STATE --> the pid was invalidated
        ///                         other values  --> it was not possible to retrieve the pid
        StdReturnType getPidPrv(pid_t& pid) const
        {
            if (AppInstId::INVALID != appid)
            {
                if (isValid)
                {
                    pid = posix_pid;
                    return StdReturnType::OK;
                }
                else
                {
                    return StdReturnType::INVALID_STATE;
                }
            }
            else
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }

        /// @brief invalidate the posix pid
        void resetPidPrv()
        {
            isValid = false;
        }

        /// @brief check if app id is found. required by base class.
        /// @param[in] app_id_ application id
        /// @retval true app id was found
        /// @retval false app id was not found
        bool isMatching(const AppInstId app_id_) override
        {
            return (app_id_ == appid);
        }

        /// @brief set the application id. required by base class.
        /// @param[in] app_id_ application id
        void setAppId(const AppInstId app_id_) override
        {
            appid = app_id_;
        }

        /// @brief get the application id
        /// @return Application id
        AppInstId getAppIdPrv() const
        {
            return appid;
        }

    private:
        pid_t posix_pid; ///< @brief corresponding posix pid
        bool isValid;    ///< @brief flag is set when posix_pid is valid
        AppInstId appid; ///< @brief application instance id
    };

    utils::AppContainer<PidPrv, MAX_PROCESSES> appContainer; ///< @brief Container of ApplicationInstance objects.
    utils::Mutex mutex;                                      ///< @brief The mutex for atomically spawning a process and setting its PID.
};

} /* namespace prd */
} /* namespace exm */

#endif
