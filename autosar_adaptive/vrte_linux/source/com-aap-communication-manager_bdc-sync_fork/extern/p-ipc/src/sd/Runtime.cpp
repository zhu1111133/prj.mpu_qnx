/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "Runtime.hpp"

namespace pipc
{
namespace sd
{
Runtime& Runtime::GetInstance(const char* name)
{
    static Runtime runtime(name);
    return runtime;
}

Runtime::~Runtime()
{
    // HINT:
    // Shutdown messages by clients deactivated to have a single source of information
    // auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::ShutDownNotification>();
    // send(clientMsg);
    getDispatcher().unregisterCbk(SdPort);

    sdListener_.stop();
    for (auto& entry : procConnectionsRegistry_)
    {
        entry.listener.stop();
    }

    // Validation for easier debugging:
    // Print a warning if Apps are still registered. They are likely to use uninitialized resources and make the
    // process crash.
    bool allAppsUnregistered = true;
    for (auto& entry : apps_)
    {
        allAppsUnregistered = allAppsUnregistered && (entry.state == AppEntry::RegisterState::kNotRegistered);
        if (entry.state != AppEntry::RegisterState::kNotRegistered)
        {
            PIPC_LOG_WARN() << "SD Runtime Destructor: App with ProviderId " << entry.app->getProviderId().toString()
                            << " is still registered, isProvider " << entry.app->isProvider() << std::endl;
        }
    }
    if (!allAppsUnregistered)
    {
        PIPC_LOG_WARN() << "Some Apps are still registered after PIPC SD Runtime destruction.\n"
                        << "Trying to use them from now will likely crash the process." << std::endl;
    }
}

void Runtime::threadSync()
{
    std::lock_guard<std::mutex> lock(threadSyncMutex_);
    // For the proc sockets, use the total count fetched at the time the registry size was taken.
    // There could have been sockets added in the meantime.
    auto procSocketCount = procConnectionsRegistry_.size();
    threadSyncCnt_       = 1U + procSocketCount;
    static_cast<void>(sdListener_.scheduleCommand(ProcessThreadSync, this));
    // HINT:
    // We are the only user of scheduleCommand and the threads are always running.
    // If we change the implementation to stop listeners, we have to adapt this mechanism.
    auto last = std::next(procConnectionsRegistry_.begin(), static_cast<int>(procSocketCount));
    for (auto entry = procConnectionsRegistry_.begin(); entry != last; entry++)
    {
        static_cast<void>(entry->listener.scheduleCommand(ProcessThreadSync, this));
    }
    threadSyncSignal_.wait();
}

void Runtime::sdSync()
{
    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::SyncIndication>();
    std::lock_guard<std::mutex> transactionLk(transactionMutex_);
    send(clientMsg);
    transactionSignal_.wait();
}

ReturnCode Runtime::registerProvider(rte::IApp& app)
{
    if (!app.isProvider())
    {
        return ReturnCode::kSdInvalidInput;
    }
    auto& providerId = app.getProviderId();
    PIPC_LOG_DEBUG() << "Registering Provider with ProviderId: " << providerId.toString() << std::endl;

    AppEntry* entry;
    {
        std::lock_guard<std::mutex> lock(appsMutex_);
        entry = apps_.get(&app);
        if (entry == nullptr)
        {
            return ReturnCode::kSdRegistryFull;
        }
        if (entry->state != AppEntry::RegisterState::kNotRegistered)
        {
            return ReturnCode::kSdAlreadyRegistered;
        }
        entry->state = AppEntry::RegisterState::kRegistrationPending;
    }

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::RegisterProviderRequest>(providerId,
                                                                                     app.getPort(),
                                                                                     app.getSegmentSize());
    ReturnCode response;
    {
        std::lock_guard<std::mutex> transactionLk(transactionMutex_);
        send(clientMsg);

        transactionSignal_.wait();
        response = lastRegisterResponse_;
    }

    {
        std::lock_guard<std::mutex> lock(appsMutex_);
        if (response == ReturnCode::kOk)
        {
            app.init(false);
            entry->state = AppEntry::RegisterState::kRegistered;
        }
    }
    return response;
}

ReturnCode Runtime::registerUser(rte::IApp& app)
{
    if (app.isProvider())
    {
        return ReturnCode::kSdInvalidInput;
    }

    auto& providerId = app.getProviderId();
    PIPC_LOG_DEBUG() << "Registerung User with ProviderId: " << providerId.toString() << std::endl;

    AppEntry* entry;
    {
        std::lock_guard<std::mutex> lock(appsMutex_);
        entry = apps_.get(&app);
        if (entry == nullptr)
        {
            return ReturnCode::kSdRegistryFull;
        }
        if (entry->state != AppEntry::RegisterState::kNotRegistered)
        {
            return ReturnCode::kSdAlreadyRegistered;
        }
        entry->state = AppEntry::RegisterState::kRegistrationPending;
    }

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::RegisterUserRequest>(providerId,
                                                                                 app.getSegmentSize(),
                                                                                 app.getPort());
    ReturnCode response;
    {
        std::lock_guard<std::mutex> transactionLk(transactionMutex_);
        send(clientMsg);

        transactionSignal_.wait();
        response = lastRegisterResponse_;
    }

    {
        std::lock_guard<std::mutex> lock(appsMutex_);
        if (response == ReturnCode::kOk)
        {
            app.init(false);
            entry->state = AppEntry::RegisterState::kRegistered;
        }
    }
    return response;
}

void Runtime::startOffer(rte::IApp& app)
{
    {
        std::lock_guard<std::mutex> lock(appsMutex_);
        auto entry = apps_.find(&app);
        if (entry == nullptr || (entry->state != AppEntry::RegisterState::kRegistered) || !app.isProvider())
        {
            return;
        }
    }

    auto& providerId = app.getProviderId();
    PIPC_LOG_DEBUG() << "StartOffer: " << providerId.toString() << std::endl;

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::StartOfferNotification>(providerId);
    send(clientMsg);
}

void Runtime::stopOffer(rte::IApp& app)
{
    {
        std::lock_guard<std::mutex> lock(appsMutex_);
        auto entry = apps_.find(&app);
        if (entry == nullptr || (entry->state != AppEntry::RegisterState::kRegistered) || !app.isProvider())
        {
            return;
        }
    }

    auto& providerId = app.getProviderId();
    PIPC_LOG_DEBUG() << "StopOffer: " << providerId.toString() << std::endl;

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::StopOfferNotification>(providerId);
    send(clientMsg);
}

void Runtime::unregisterProvider(rte::IApp& app)
{
    auto& providerId = app.getProviderId();
    {
        std::lock_guard<std::mutex> lock(appsMutex_);
        auto entry = apps_.find(&app);
        if (entry == nullptr || (entry->state == AppEntry::RegisterState::kNotRegistered))
        {
            return;
        }

        PIPC_LOG_DEBUG() << "Unregister Provider: " << providerId.toString() << std::endl;
        entry->state = AppEntry::RegisterState::kNotRegistered;
    }

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::UnregisterProviderNotification>(providerId);
    send(clientMsg);
}

void Runtime::unregisterUser(rte::IApp& app)
{
    auto& providerId = app.getProviderId();
    {
        std::lock_guard<std::mutex> lock(appsMutex_);
        auto entry = apps_.find(&app);
        if (entry == nullptr || (entry->state == AppEntry::RegisterState::kNotRegistered))
        {
            return;
        }

        PIPC_LOG_DEBUG() << "UnregisterUser: " << providerId.toString() << std::endl;
        entry->state = AppEntry::RegisterState::kNotRegistered;
        if (entry->app->getSegmentSize() > 0UL)
        {
            PIPC_LOG_DEBUG() << "UnregisterUser: sending UnregisterUserNotification" << std::endl;
            auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::UnregisterUserNotification>(providerId,
                                                                                                app.getPort());
            send(clientMsg);
        }

        for (auto user = apps_.begin(); user != apps_.end(); user++)
        {
            if ((user->state == AppEntry::RegisterState::kRegistered) && !user->app->isProvider()
                && user->app->getProviderId() == providerId)
            {
                return;
            }
        }
    }

    // at this point we don't have any registered users
    PIPC_LOG_DEBUG() << "UnregisterUser: sending StopFindProviderNotification" << std::endl;
    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::StopFindProviderNotification>(providerId);
    send(clientMsg);
}

Runtime::Runtime(const char* name)
{
    init(name);
}

void Runtime::init(const char* name)
{
    char procIdentifier[PIPC_MAX_PROCID_STRING_LENGTH]{static_cast<char>(0)};

    const char* envProcIdentifier = getenv("PROCESSIDENTIFIER");
    if (envProcIdentifier != nullptr)
    {
        strcpy(procIdentifier, envProcIdentifier);
    }
    else if (name != nullptr)
    {
        strcpy(procIdentifier, name);
    }
    else
    {
        utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                           "No name or env variable provided to the SD Runtime!");
    }

    if (strlen(procIdentifier) == 0UL)
    {
        utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral, "No procIdentifier provided to the SD Runtime!");
    }

    PIPC_LOG_DEBUG() << "Starting SD Runtime with Process Id " << procIdentifier << std::endl;
    strcpy(processId_, procIdentifier);

    // Registration at the proc_reg server
    {
        proc_reg::ClientMsg request;
        proc_reg::ServerMsg response;
        request.id = proc_reg::ClientMsg::Id::kRegisterReq;
        strcpy(request.procIdentifier, procIdentifier);
        ReturnCode ret;
        uint8_t numTries = 20U;

        while (numTries > 0U)
        {
            ret = client_.sendRequest(request, response);
            if (ret == ReturnCode::kOk)
            {
                break;
            }
            usleep(100000U);
            numTries--;
        }

        if (ret != ReturnCode::kOk)
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                               "Client was not able to establish a connection with the server!",
                                               ret);
        }

        if (response.id != proc_reg::ServerMsg::Id::kRegisterAck)
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                               "Process registration denied by the server!",
                                               ReturnCode::kPermissionDenied);
        }

        nodeId_ = response.nodeId;
    }

    ReturnCode ret;
    ret = sdSocket_.connect(nodeId_);
    if (ret != ReturnCode::kOk)
    {
        utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral, "Cannot connect to sd socket!", ret);
    }

    ret = getDispatcher().registerCbk(SdPort, &ReceiveSdMessage, *this);
    if (ret != ReturnCode::kOk)
    {
        utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                           "Could not register SdPort at MsgDispatcher!",
                                           ret);
    }

    sdListener_.start();
}

void Runtime::ProcessThreadSync(Runtime* obj)
{
    obj->processThreadSync();
}

inline void Runtime::processThreadSync()
{
    auto cnt = threadSyncCnt_.fetch_sub(1U, std::memory_order_acq_rel);
    if (cnt == 1U)
    {
        threadSyncSignal_.post();
    }
}

void Runtime::ReceiveSdMessage(Runtime& obj, network::Socket& socket, transport::Datagram<ServerMsgs::Container>* msg)
{
    obj.receiveSdMessage(socket, *msg);
}

inline void Runtime::receiveSdMessage(network::Socket& socket, transport::Datagram<ServerMsgs::Container>& msg)
{
    // Assert for the correct identity of the daemon
    if (&socket != &sdSocket_)
    {
        PIPC_LOG_ERROR() << "Pipc Sd Runtime: Got message with invalid identity." << std::endl;
        return;
    }

    auto& serverMsg = msg.payload();
    switch (serverMsg.index())
    {
    case sd::ServerMsgs::kRegisterProviderReply:
    {
        receiveRegisterProviderReply(serverMsg.get<sd::ServerMsgs::RegisterProviderReply>());
        break;
    }
    case sd::ServerMsgs::kRegisterUserReply:
    {
        receiveRegisterUserReply(serverMsg.get<sd::ServerMsgs::RegisterUserReply>());
        break;
    }
    case sd::ServerMsgs::kProviderOnlineNotification:
    {
        receiveProviderOnlineNotification(serverMsg.get<sd::ServerMsgs::ProviderOnlineNotification>());
        break;
    }
    case sd::ServerMsgs::kProviderOfflineNotification:
    {
        receiveProviderOfflineNotification(serverMsg.get<sd::ServerMsgs::ProviderOfflineNotification>());
        break;
    }
    case sd::ServerMsgs::kSocketOnlineNotification:
    {
        receiveSocketOnlineNotification(serverMsg.get<sd::ServerMsgs::SocketOnlineNotification>());
        break;
    }
    case sd::ServerMsgs::kSocketOfflineNotification:
    {
        receiveSocketOfflineNotification(serverMsg.get<sd::ServerMsgs::SocketOfflineNotification>());
        break;
    }
    case sd::ServerMsgs::kSyncAcknowledge:
    {
        receiveSyncAcknowledge();
        break;
    }
    default:
    {
        PIPC_LOG_ERROR() << "Unknown ServerMsg with index: " << static_cast<size_t>(serverMsg.index()) << std::endl;
        break;
    }
    }
}

inline void Runtime::receiveRegisterProviderReply(const sd::ServerMsgs::RegisterProviderReply& msg)
{
    PIPC_LOG_DEBUG() << "Received RegisterProvider reply for ProviderId " << msg.providerId.toString() << ": "
                     << ToString(msg.retCode) << std::endl;
    lastRegisterResponse_ = msg.retCode;
    transactionSignal_.post();
}

inline void Runtime::receiveRegisterUserReply(const sd::ServerMsgs::RegisterUserReply& msg)
{
    PIPC_LOG_DEBUG() << "Received RegisterUser reply for ProviderId " << msg.providerId.toString() << ": "
                     << ToString(msg.retCode) << std::endl;
    lastRegisterResponse_ = msg.retCode;
    transactionSignal_.post();
}

inline void Runtime::receiveProviderOnlineNotification(const sd::ServerMsgs::ProviderOnlineNotification& msg)
{
    PIPC_LOG_DEBUG() << "Received ProviderOnlineNotification : " << msg.providerId.toString() << std::endl;
    auto socketEntry = procConnectionsRegistry_.find(msg.socketId);
    if (socketEntry)
    {
        std::lock_guard<std::mutex> lock(appsMutex_);
        uint16_t idx = 0U;
        for (auto entry = apps_.begin(); entry != apps_.end(); entry++)
        {
            auto app = entry->app;
            // Users that are kRegistered and kRegistrationPending will receive the notification
            if ((entry->state != AppEntry::RegisterState::kNotRegistered) && !app->isProvider()
                && app->getProviderId() == msg.providerId)
            {
                PIPC_LOG_DEBUG() << "Notifying user no. : " << idx++ << std::endl;
                app->onProviderOnline(socketEntry->socket, msg.providerPort);
            }
        }
    }
}

inline void Runtime::receiveProviderOfflineNotification(const sd::ServerMsgs::ProviderOfflineNotification& msg)
{
    PIPC_LOG_DEBUG() << "Received ProviderOfflineNotification: " << msg.providerId.toString() << std::endl;
    std::lock_guard<std::mutex> lock(appsMutex_);
    for (auto entry = apps_.begin(); entry != apps_.end(); entry++)
    {
        auto app = entry->app;
        // Users that are kRegistered and kRegistrationPending will receive the notification
        if ((entry->state != AppEntry::RegisterState::kNotRegistered) && !app->isProvider()
            && app->getProviderId() == msg.providerId)
        {
            app->onProviderOffline();
        }
    }
}

inline void Runtime::receiveSocketOnlineNotification(const sd::ServerMsgs::SocketOnlineNotification& msg)
{
    PIPC_LOG_DEBUG() << "Received notification to connect to : " << msg.socketId << std::endl;
    if (procConnectionsRegistry_.addConnection(msg.socketId, msg.nodeId, msg.connectionMode))
    {
        PIPC_LOG_INFO() << "Connected to node id: " << msg.nodeId << ", socket id: " << msg.socketId << std::endl;
    }
    else
    {
        PIPC_LOG_ERROR() << "Failed to connect to socket id:  " << msg.socketId << std::endl;
    }
}

inline void Runtime::receiveSocketOfflineNotification(const sd::ServerMsgs::SocketOfflineNotification& msg)
{
    PIPC_LOG_DEBUG() << "Received SocketOfflineNotification for socket id: " << msg.socketId << std::endl;
    auto socketEntry = procConnectionsRegistry_.find(msg.socketId);
    if (socketEntry)
    {
        {
            std::lock_guard<std::mutex> lock(appsMutex_);
            for (auto entry = apps_.begin(); entry != apps_.end(); entry++)
            {
                // Users that are kRegistered and kRegistrationPending will receive the notification
                if (entry->state != AppEntry::RegisterState::kNotRegistered)
                {
                    entry->app->onSocketOffline(socketEntry->socket);
                }
            }
        }
        // After the discussions from Story 18063, for now we can still listen
        // on the socket even if the process is dead.
        // socketEntry->listener.stop();
    }
}

inline void Runtime::receiveSyncAcknowledge()
{
    PIPC_LOG_DEBUG() << "Received SyncAcknowledge" << std::endl;
    transactionSignal_.post();
}

template<typename T>
inline void Runtime::send(T& msg)
{
    auto ret = sdSocket_.trySend(msg);
    if (ret != ReturnCode::kOk)
    {
        utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral, "Could not send SD message to Daemon!");
    }
}

} // namespace sd
} // namespace pipc
