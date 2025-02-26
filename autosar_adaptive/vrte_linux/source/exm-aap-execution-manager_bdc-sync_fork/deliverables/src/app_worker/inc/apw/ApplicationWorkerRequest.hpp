//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ApplicationWorkerRequest.hpp
/// @brief       ApplicationWorkerRequest definition
/// @copyright   Robert Bosch GmbH 2018
/// @author      Arnaud Riess

#ifndef APPLICATIONWORKERREQUEST_HPP_
#define APPLICATIONWORKERREQUEST_HPP_

// interfaces
#include "apl/IAppInstanceLauncher.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "apw/IAppInstanceWorkerNotificator.hpp"
#include "apl/IProcess.hpp"

#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "utils/AppInstStatus.hpp"
#include "utils/IpcChannel.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{
namespace apw
{

/// @brief Manages an start or stop request for an application
class ApplicationWorkerRequest : public IAppInstanceLauncherNotificator
{
public:
    /// @brief Constructor
    ApplicationWorkerRequest();

    /// @brief Destructor
    ~ApplicationWorkerRequest() override;

    /// @brief prevent copy construction
    ApplicationWorkerRequest(const ApplicationWorkerRequest& other) = delete;

    /// @brief prevent copy assignment
    ApplicationWorkerRequest& operator=(const ApplicationWorkerRequest& other) = delete;

    // rule of five
    ApplicationWorkerRequest(ApplicationWorkerRequest&& other) = delete;
    ApplicationWorkerRequest& operator=(ApplicationWorkerRequest&& other) = delete;

    /// @brief See also description of IAppInstanceLauncherNotificator
    /// @param appInstId App Id
    /// @param appInstStatus App status
    /// @param termState Terminate status of the application
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType
    AppInstStatusChanged(const AppInstId& appInstId_, const AppInstStatus& appInstStatus_, const apl::IProcess::AppTermState termState_) override;

    /// @brief Initializes this ApplicationWorkerRequest object
    /// @param channel Reference to the IPC channel used
    void Init(utils::IpcChannel& channel_);

    /// @brief Calls a start request to the APL
    /// @param appLauncher App launcher notificator
    /// @param appInstId App Id
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType Start(IAppInstanceLauncher& appLauncher, const AppInstId appInstId_);

    /// @brief Calls a stop request to the APL
    /// @param appLauncher App launcher notificator
    /// @param appInstId App Id
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType Stop(IAppInstanceLauncher& appLauncher, const AppInstId appInstId_);

    /// @brief Sends the notification from APL to the IPC channel
    /// @param appInstStatus App status
    /// @param appInstId App Id
    /// @param termState App terminated state
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType Notify(const AppInstId appInstId_, const AppInstStatus appInstStatus_, const apl::IProcess::AppTermState termState_);

    /// @brief Tries to reserve this ApplicationWorkerRequest
    /// @param handler_ Pointer to the object implementing IAppInstanceWorkerNotificator
    /// @attention This Method is NOT reentrant! It must be protected by a guard when called!
    /// @return true if it was possible to reserve the object
    /// @return StdReturnType
    /// @retval OK for success
    bool ReserveIfPossible(IAppInstanceWorkerNotificator* const handler_);

    /// @brief frees this ApplicationWorkerRequest
    /// @attention This Method is NOT reentrant! It must be protected by a guard when called!
    void Free();

private:
    IAppInstanceWorkerNotificator*
        handler; ///< Where to notify. Note that this pointer is used to allocate the
                 ///< ApplicationWorkerRequest: if it is equal to nullptr, then it is free.
    utils::IpcChannel channel;           ///< The utils::IpcChannel to use.
    bool channelInitialized;             ///< Whether the channel got initialized.
    AppInstId expectedAppInstId;         ///< Expected application id of the notification
    AppInstStatus expectedAppInstStatus; ///< Expected status of the application
};

/// @brief Class implementing the message format for worker notification.
class ApplicationWorkerMessage
{
public:
    ApplicationWorkerRequest* workerRequest = nullptr; ///< Worker request that needs to notify
    AppInstId appInstId;                               ///< Application id of the notification
    AppInstStatus appInstStatus;                       ///< Status of the application
    apl::IProcess::AppTermState termState;             ///< Terminate status of the application
};
}
}

#endif // APPLICATIONLAUNCHER_HPP_
