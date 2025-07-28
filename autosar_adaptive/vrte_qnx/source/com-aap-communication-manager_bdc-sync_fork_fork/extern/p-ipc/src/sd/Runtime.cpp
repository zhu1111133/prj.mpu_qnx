//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Runtime.hpp"

namespace pipc
{
namespace sd
{
Runtime& Runtime::GetInstance(const char* name)
{
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true) */
    // clang-format on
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
        allAppsUnregistered = allAppsUnregistered && (entry.state == AppEntry::EntryState::kFree);
        if (entry.state == AppEntry::EntryState::kUsed)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_WARN() << "SD Runtime Destructor: App with ProviderId " << entry.app->getProviderId().toString()
                            << " is still registered, isProvider " << entry.app->isProvider() ;
            // clang-format on
        }
    }
    if (!allAppsUnregistered)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_WARN() << "Some Apps are still registered after PIPC SD Runtime destruction.\n"
                        << "Trying to use them from now will likely crash the process." ;
        // clang-format on
    }
}

void Runtime::threadSync()
{
    // clang-format off
    // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
    std::lock_guard<std::mutex> lock(threadSyncMutex_);
    // clang-format on
    
    // For the proc sockets, use the total count fetched at the time the registry size was taken.
    // There could have been sockets added in the meantime.
    auto procSocketCount = procConnectionsRegistry_.size();
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE] The maximum value of the return value of size() is PIPC_MAX_PROC_CONNECTIONS(64), so it will never exceed the limit.
    threadSyncCnt_ = 1U + procSocketCount;
    // clang-format on
    auto command = network::Listener<transport::MsgDispatcher>::Command::create<decltype(&Runtime::processThreadSync),
                                                                                &Runtime::processThreadSync>(*this);
    static_cast<void>(sdListener_.scheduleCommand(command));
    // HINT:
    // We are the only user of scheduleCommand and the threads are always running.
    // If we change the implementation to stop listeners, we have to adapt this mechanism.
    auto last = std::next(procConnectionsRegistry_.begin(), static_cast<std::ptrdiff_t>(procSocketCount));
    for (size_t idx{0U}; procConnectionsRegistry_.at(idx) != last; idx++)
    {
        static_cast<void>(procConnectionsRegistry_.at(idx)->listener.scheduleCommand(command));
    }
    threadSyncSignal_.wait();
}

void Runtime::sdSync(bool ignoreFillLevel)
{
    if (ignoreFillLevel || sdSocket_.isHalfFull())
    {
        auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::SyncIndication>();
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.        
        std::lock_guard<std::mutex> transactionLk(transactionMutex_);
        // clang-format on        
        send(clientMsg);
        transactionSignal_.wait();
    }
}

ReturnCode Runtime::registerProvider(rte::IApp& app)
{
    if (!app.isProvider())
    {
        return ReturnCode::kSdInvalidInput;
    }
    auto& providerId = app.getProviderId();
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Registering Provider with ProviderId: " << providerId.toString() ;
    // clang-format on
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lock(appsMutex_);
        // clang-format on
        bool exists = false;
        AppEntry* entry{apps_.get(&app, exists)};
        if (entry == nullptr)
        {
            return ReturnCode::kSdRegistryFull;
        }
        if (exists)
        {
            return ReturnCode::kSdAlreadyRegistered;
        }
    }

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::RegisterProviderRequest>(providerId,
                                                                                     app.getPort(),
                                                                                     app.getSegmentSize());
    ReturnCode response;
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> transactionLk(transactionMutex_);
        // clang-format on        
        send(clientMsg);

        transactionSignal_.wait();
        response = lastRegisterResponse_;
    }

    if (response == ReturnCode::kOk)
    {
        app.init(false);
    }
    else
    {
        if (response == ReturnCode::kSdIamGrantDenied)
        {
            app.setGrantDenied();
        }
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> appLk(appsMutex_);
        // clang-format on
        apps_.free(&app);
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
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Registering User with ProviderId: " << providerId.toString() ;
    // clang-format on
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lock(appsMutex_);
        // clang-format on
        bool exists = false;
        AppEntry* entry{apps_.get(&app, exists)};
        if (entry == nullptr)
        {
            return ReturnCode::kSdRegistryFull;
        }
        if (exists)
        {
            return ReturnCode::kSdAlreadyRegistered;
        }
    }

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::RegisterUserRequest>(providerId,
                                                                                 app.getSegmentSize(),
                                                                                 app.getPort());
    ReturnCode response;
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE]  Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> transactionLk(transactionMutex_);
        // clang-format on
        send(clientMsg);

        transactionSignal_.wait();
        response = lastRegisterResponse_;
    }

    if (response == ReturnCode::kOk)
    {
        app.init(false);
    }
    else
    {
        if (response == ReturnCode::kSdIamGrantDenied)
        {
            app.setGrantDenied();
        }
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> appLk(appsMutex_);
        // clang-format on
        apps_.free(&app);
    }

    return response;
}

void Runtime::startOffer(rte::IApp& app)
{
    if (!app.isProvider())
    {
        return;
    }

    auto& providerId = app.getProviderId();
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "StartOffer: " << providerId.toString() ;
    // clang-format on

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::StartOfferNotification>(providerId);
    send(clientMsg);
    sdSync();
}

void Runtime::stopOffer(rte::IApp& app)
{
    if (!app.isProvider())
    {
        return;
    }

    auto& providerId = app.getProviderId();
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "StopOffer: " << providerId.toString() ;
    // clang-format on

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::StopOfferNotification>(providerId);
    send(clientMsg);
    sdSync();
}

void Runtime::unregisterProvider(rte::IApp& app)
{
    auto& providerId = app.getProviderId();
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lock(appsMutex_);
        // clang-format on
        apps_.free(&app);
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Unregister Provider: " << providerId.toString() ;
        // clang-format on
    }

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::UnregisterProviderNotification>(providerId);
    send(clientMsg);
    sdSync();
}

void Runtime::unregisterUser(rte::IApp& app)
{
    auto& providerId = app.getProviderId();
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lock(appsMutex_);
        // clang-format on
        apps_.free(&app);
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "UnregisterUser: " << providerId.toString() ;
        // clang-format on
        if (app.getSegmentSize() > 0UL)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_DEBUG() << "UnregisterUser: sending UnregisterUserNotification" ;
            // clang-format on
            auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::UnregisterUserNotification>(providerId,
                                                                                                app.getPort());
            send(clientMsg);
        }

        for (size_t idx{0U}; apps_.at(idx) != apps_.end(); idx++)
        {
            if ((apps_.at(idx)->state == AppEntry::EntryState::kUsed) && !apps_.at(idx)->app->isProvider()
                && (apps_.at(idx)->app->getProviderId() == providerId))
            {
                return;
            }
        }
    }

    // at this point we don't have any registered users
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "UnregisterUser: sending StopFindProviderNotification" ;
    // clang-format on
    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::StopFindProviderNotification>(providerId);
    send(clientMsg);
    sdSync();
}
/** @brief Constructor used for testing. */
// clang-format off
/* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Constructor initialization will not work as the attributes of the class are dependent one of another, so attributes initialization is preferred in this case.", true_no_defect) */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used for testing.
Runtime::Runtime(const char* name) : rte::IRuntime()
// clang-format on
{
    init(name);
}

void Runtime::init(const char* name)
{
    char procIdentifier[PIPC_MAX_PROCID_STRING_LENGTH]{static_cast<char>(0)};
    const char* envProcIdentifier = getenv("PROCESSIDENTIFIER");
    if (envProcIdentifier != nullptr)
    {
        const size_t envLen{strnlen(envProcIdentifier, PIPC_MAX_PROCID_STRING_LENGTH)};
        if (envLen < PIPC_MAX_PROCID_STRING_LENGTH)
        {
            static_cast<void>(strncpy(procIdentifier, envProcIdentifier, envLen));
        }
        else
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                               "env variable exceeding the max length provided to the SD Runtime!");
        }
    }
    else if (name != nullptr)
    {
        const size_t nameLen{strnlen(name, PIPC_MAX_PROCID_STRING_LENGTH)};
        if (nameLen < PIPC_MAX_PROCID_STRING_LENGTH)
        {
            static_cast<void>(strncpy(procIdentifier, name, nameLen));
        }
        else
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                               "name variable exceeding the max length provided to the SD Runtime!");
        }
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

    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Starting SD Runtime with Process Id " << procIdentifier ;
    // clang-format on
    static_cast<void>(strcpy(processId_, procIdentifier));

    // Registration at the proc_reg server
    {
        proc_reg::ClientMsg request;
        proc_reg::ServerMsg response;
        request.id = proc_reg::ClientMsg::Id::kRegisterReq;
        static_cast<void>(strcpy(request.procIdentifier, procIdentifier));
        ReturnCode ret;
        // numTries is set to 45 as this is the smallest stable number to run binary tests with qnx build without kvm locally.
        uint8_t numTries = 45U;

        while (numTries > 0U)
        {
            ret = client_.sendRequest(request, response);
            if (ret == ReturnCode::kOk)
            {
                break;
            }
            static_cast<void>(usleep(100000U));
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

    auto callback = MsgDispatcher::CallbackType::create<decltype(&ReceiveSdMessage), &ReceiveSdMessage>(*this);
    ret           = getDispatcher().registerCbk(SdPort, callback);
    if (ret != ReturnCode::kOk)
    {
        utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                           "Could not register SdPort at MsgDispatcher!",
                                           ret);
    }

    sdListener_.start();
}

inline void Runtime::processThreadSync()
{
    auto cnt = threadSyncCnt_.fetch_sub(1U, std::memory_order_acq_rel);
    if (cnt == 1U)
    {
        threadSyncSignal_.post();
    }
}

void Runtime::ReceiveSdMessage(Runtime& obj, network::Socket& socket, transport::Datagram<ServerMsgs::Container>& msg)
{
    obj.receiveSdMessage(socket, msg);
}

inline void Runtime::receiveSdMessage(network::Socket& socket, transport::Datagram<ServerMsgs::Container>& msg)
{
    // Assert for the correct identity of the daemon
    if (&socket != &sdSocket_)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_ERROR() << "Pipc Sd Runtime: Got message with invalid identity." ;
        // clang-format on
        return;
    }

    auto& serverMsg = msg.payload();
    sd::ServerMsgs::Type type{static_cast<sd::ServerMsgs::Type>(serverMsg.index())};
    switch (type)
    {
    case sd::ServerMsgs::Type::kRegisterProviderReply:
    {
        receiveRegisterProviderReply(serverMsg.get<sd::ServerMsgs::RegisterProviderReply>());
        break;
    }
    case sd::ServerMsgs::Type::kRegisterUserReply:
    {
        receiveRegisterUserReply(serverMsg.get<sd::ServerMsgs::RegisterUserReply>());
        break;
    }
    case sd::ServerMsgs::Type::kProviderOnlineNotification:
    {
        receiveProviderOnlineNotification(serverMsg.get<sd::ServerMsgs::ProviderOnlineNotification>());
        break;
    }
    case sd::ServerMsgs::Type::kProviderOfflineNotification:
    {
        receiveProviderOfflineNotification(serverMsg.get<sd::ServerMsgs::ProviderOfflineNotification>());
        break;
    }
    case sd::ServerMsgs::Type::kSocketOnlineNotification:
    {
        receiveSocketOnlineNotification(serverMsg.get<sd::ServerMsgs::SocketOnlineNotification>());
        break;
    }
    case sd::ServerMsgs::Type::kSocketOfflineNotification:
    {
        receiveSocketOfflineNotification(serverMsg.get<sd::ServerMsgs::SocketOfflineNotification>());
        break;
    }
    case sd::ServerMsgs::Type::kSyncAcknowledge:
    {
        receiveSyncAcknowledge();
        break;
    }
    case sd::ServerMsgs::Type::kConnectionRefusedNotification:
    {
        receiveConnectionRefusedNotification();
        break;
    }
    default:
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_ERROR() << "Unknown ServerMsg with index: " << static_cast<size_t>(serverMsg.index()) ;
        // clang-format on
        break;
    }
    }
}

inline void Runtime::receiveRegisterProviderReply(const sd::ServerMsgs::RegisterProviderReply& msg)
{
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Received RegisterProvider reply for ProviderId " << msg.providerId.toString() << ": "
                     << ToString(msg.retCode) ;
    // clang-format on
    lastRegisterResponse_ = msg.retCode;
    transactionSignal_.post();
}

inline void Runtime::receiveRegisterUserReply(const sd::ServerMsgs::RegisterUserReply& msg)
{
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Received RegisterUser reply for ProviderId " << msg.providerId.toString() << ": "
                     << ToString(msg.retCode) ;
    // clang-format on
    lastRegisterResponse_ = msg.retCode;
    transactionSignal_.post();
}

inline void Runtime::receiveProviderOnlineNotification(const sd::ServerMsgs::ProviderOnlineNotification& msg)
{
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Received ProviderOnlineNotification : " << msg.providerId.toString() ;
    // clang-format on
    auto socketEntry = procConnectionsRegistry_.find(msg.socketId);
    if (socketEntry != nullptr)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lock(appsMutex_);
        // clang-format on
        uint16_t idx = 0U;
        for (size_t j{0U}; apps_.at(j) != apps_.end(); j++)
        {
            auto app = apps_.at(j)->app;
            if ((apps_.at(j)->state == AppEntry::EntryState::kUsed) && !app->isProvider()
                && (app->getProviderId() == msg.providerId))
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                // coverity[autosar_cpp14_a4_7_1_violation] There is no case when this calculation causes data loss, because the limit of uint16_t is not reached.
                PIPC_LOG_DEBUG() << "Notifying user no. : " << idx++ ;
                // clang-format on
                app->onProviderOnline(socketEntry->socket, msg.providerPort);
            }
        }
    }
}

inline void Runtime::receiveProviderOfflineNotification(const sd::ServerMsgs::ProviderOfflineNotification& msg)
{
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Received ProviderOfflineNotification: " << msg.providerId.toString() ;
    // clang-format on
    // clang-format off
    // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
    std::lock_guard<std::mutex> lock(appsMutex_);
    // clang-format on
    for (size_t idx{0U}; apps_.at(idx) != apps_.end(); idx++)
    {
        auto app = apps_.at(idx)->app;
        if ((apps_.at(idx)->state == AppEntry::EntryState::kUsed) && !app->isProvider()
            && (app->getProviderId() == msg.providerId))
        {
            app->onProviderOffline();
        }
    }
}

inline void Runtime::receiveSocketOnlineNotification(sd::ServerMsgs::SocketOnlineNotification msg)
{
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Received notification to connect to : " << msg.socketId ;
    // clang-format on
    if (procConnectionsRegistry_.addConnection(msg))
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_INFO() << "Connected to node id: " << static_cast<uint32_t>(msg.nodeId) << ", socket id: " << msg.socketId ;
        // clang-format on
    }
    else
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_ERROR() << "Failed to connect to socket id:  " << msg.socketId ;
        // clang-format on
    }
}

inline void Runtime::receiveSocketOfflineNotification(sd::ServerMsgs::SocketOfflineNotification msg)
{
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Received SocketOfflineNotification for socket id: " << msg.socketId ;
    // clang-format on
    auto socketEntry = procConnectionsRegistry_.find(msg.socketId);
    if (socketEntry != nullptr)
    {
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
            std::lock_guard<std::mutex> lock(appsMutex_);
            // clang-format on
            for (size_t idx{0U}; apps_.at(idx) != apps_.end(); idx++)
            {
                if (apps_.at(idx)->state == AppEntry::EntryState::kUsed)
                {
                    apps_.at(idx)->app->onSocketOffline(socketEntry->socket);
                }
            }
        }
        socketEntry->socket.setTxDirtyFlag(false);
        // After the discussions from Story 18063, for now we can still listen
        // on the socket even if the process is dead.
        // socketEntry->listener.stop();
    }

    auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::SocketOfflineCompleteNotification>(msg.socketId);
    send(clientMsg);
}

inline void Runtime::receiveSyncAcknowledge()
{
    // clang-format off
    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
    PIPC_LOG_DEBUG() << "Received SyncAcknowledge" ;
    // clang-format on
    transactionSignal_.post();
}

inline void Runtime::receiveConnectionRefusedNotification()
{
    utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral, "Process violates the limit of connection threads");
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

void Runtime::setConnectionThreadPoolSize(uint8_t threadPoolSize)
{
    if (threadPoolSize > 0U)
    {
        procConnectionsRegistry_.setThreadPoolSize(threadPoolSize);
        auto clientMsg = ClientMsgs::CreateDatagram<ClientMsgs::ThreadPoolSizeNotification>(threadPoolSize);
        send(clientMsg);
        sdSync();
    }
}

} // namespace sd
} // namespace pipc
