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

/// @file        ApplicationWorker.hpp
/// @brief       ApplicationWorker class definition
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#ifndef APPLICATIONWORKER_HPP_
#define APPLICATIONWORKER_HPP_

// interfaces
#include "apw/IAppInstanceWorker.hpp"
#include "apw/IAppInstanceWorkerNotificator.hpp"
#include "apl/IAppInstanceLauncher.hpp"
#include "rep/ICriticalError.hpp"

#include "utils/Pipe.hpp"
#include "utils/Thread.hpp"
#include "utils/IpcChannel.hpp"
#include "utils/Mutex.hpp"
#include "utils/StdReturnType.hpp"

#include "apw/ApplicationWorkerRequest.hpp"
#include "apw/ApplicationWorkerConfig.hpp"

#include <atomic>

namespace exm
{
namespace apw
{

/// @brief    Main apw class
 /* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an interface class.", false) */
class ApplicationWorker : public IAppInstanceWorker, public utils::IThread
{
public:
    /// @brief Default constructor deleted.
    ApplicationWorker() = delete;

    /// @brief Constructor
    /// @param[in]  appLauncher_    Reference to an object implementing the IAppInstanceLauncher
    /// interface
    /// @param[in]  criticalError_  Reference to an object implementing the rep::ICriticalError
    /// interface
    ApplicationWorker(IAppInstanceLauncher& appLauncher_, rep::ICriticalError& criticalError_);

    /// @brief Destructor
    ~ApplicationWorker() override = default;

    /// @brief No copy constructor needed.
    ApplicationWorker(const ApplicationWorker&) = delete;

    /// @brief No copy assignment operator needed.
    ApplicationWorker& operator=(const ApplicationWorker&) = delete;

    // rule of five
    ApplicationWorker(ApplicationWorker&&) = delete;
    ApplicationWorker& operator=(ApplicationWorker&&) = delete;

    /// @brief Starts the execution of the ApplicationWorker
    /// @param pipe_ Reference to an initialized utils::Pipe object.
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType Start(const utils::Pipe& pipe_);

    /// @brief Cancels the execution of the ApplicationWorker
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType Cancel();

    /// @brief Joins the thread of the ApplicationWorker
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType Join();

    /// @brief Start request for an application. See also description of IAppInstanceWorker.
    /// @param[in]  appInstId       Application Instance ID
    /// @param[in]  handler         Notification handler
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType StartAppInst(const AppInstId& appInstId, IAppInstanceWorkerNotificator* const handler) override;

    /// @brief Request for verification of unexpected termination outside a state transition.
    /// @param[in]  appInstId       Application Instance ID
    /// @param[in]  handler         Notification handler
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType StartCheckingForUnexpectedTermination(const AppInstId appInstId, IAppInstanceWorkerNotificator* const handler) override;

    /// @brief Stop request for an application. See also description of IAppInstanceWorker.
    /// @param[in]  appInstId       Application Instance ID
    /// @param[in]  handler         Notification handler
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType StopAppInst(const AppInstId& appInstId, IAppInstanceWorkerNotificator* const handler) override;

private:
    ApplicationWorkerRequest requestArray[MAX_APP_WORKER_REQUESTS]; ///< Pool of ApplicationWorkerRequest
    IAppInstanceLauncher& appLauncher;     ///< Reference to an object implementing the IAppInstanceLauncher interface
    rep::ICriticalError& criticalError;    ///< Reference to an object implementing the rep::ICriticalError interface
    utils::Thread NotificationThread;      ///< Thread that serializes the notficiation using the
                                           ///< NotificationChannel
    utils::IpcChannel NotificationChannel; ///< IPC used for serializing the notifications
    utils::Mutex RequestGuard;             ///< Mutex that protects the allocation of ApplicationWorkerRequest
    bool isStarted;                        ///< True, if the ApplicationWorker was started
    std::atomic<uint8_t> cancelFlag;       ///< True, if the ApplicationWorker was cancelled

    /// @brief Handles the received requests
    void routine() override;

    /// @brief Thread handler of the NotificationThread
    /// @param handler pointer to the object implementing IAppInstanceWorkerNotificator
    /// @return ApplicationWorkerRequest
    /// @retval nullptr if it was not possible to reserve a slot in the pool
    ApplicationWorkerRequest* GetFreeRequest(IAppInstanceWorkerNotificator* const handler);

    /// @brief Frees a given request worker. This private method takes care of properly locking the
    /// request worker allocator.
    /// @param workerRequest ApplicationWorkerRequest object to free.
    /// @return StdReturnType
    /// @retval OK if success
    StdReturnType FreeRequest(ApplicationWorkerRequest* const workerRequest);
};
} // namespace apw
} // namespace exm

#endif // APPLICATIONWORKER_HPP_
