//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ApplicationWorker.hpp
/// @brief       ApplicationWorker class definition
/// @copyright   Robert Bosch GmbH 2018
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

namespace exm
{
namespace apw
{

/// @brief    Main apw class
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
    ~ApplicationWorker() override;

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
    StdReturnType
    StartAppInst(const AppInstId& appInstId, IAppInstanceWorkerNotificator* const handler) override;

    /// @brief Stop request for an application. See also description of IAppInstanceWorker.
    /// @param[in]  appInstId       Application Instance ID
    /// @param[in]  handler         Notification handler
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType
    StopAppInst(const AppInstId& appInstId, IAppInstanceWorkerNotificator* const handler) override;

private:
    ApplicationWorkerRequest
        requestArray[MAX_APP_WORKER_REQUESTS]; ///< Pool of ApplicationWorkerRequest
    IAppInstanceLauncher&
        appLauncher; ///< Reference to an object implementing the IAppInstanceLauncher interface
    rep::ICriticalError&
        criticalError; ///< Reference to an object implementing the rep::ICriticalError interface
    utils::Thread NotificationThread;      ///< Thread that serializes the notficiation using the
                                           ///< NotificationChannel
    utils::IpcChannel NotificationChannel; ///< IPC used for serializing the notifications
    utils::Mutex RequestGuard; ///< Mutex that protects the allocation of ApplicationWorkerRequest
    bool isStarted;            ///< True, if the ApplicationWorker was started
    uint8_t cancelFlag;        ///< True, if the ApplicationWorker was cancelled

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
}
}

#endif // APPLICATIONWORKER_HPP_
