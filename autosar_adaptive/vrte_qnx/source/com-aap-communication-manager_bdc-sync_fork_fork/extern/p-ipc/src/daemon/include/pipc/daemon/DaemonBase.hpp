//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_DAEMON_DAEMONBASE_HPP
#define PIPC_DAEMON_DAEMONBASE_HPP

#include "ContextContainer.hpp"
#include "ProcRegistry.hpp"
#include "ProcSocketRegistry.hpp"
#include "SdRegistry.hpp"
#include "SdSocket.hpp"
#include "SegmentContainer.hpp"
#include "pipc/daemon/SdEntry.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/proc_reg/Server.hpp"
#include "pipc/sd/ClientMsg.hpp"
#include "pipc/sd/ServerMsg.hpp"
#include "pipc/transport/Runtime.hpp"

#include <memory>
#include <mutex>
#include <thread>

namespace pipc
{
namespace daemon
{
/**
 * @brief The daemon's base class.
 */
class DaemonBase
{
    using Permission     = utils::Permission;
    using ConnectionMode = pimp::ConnectionMode;

public:
    /** @brief Constructor with registration at the MsgDispatcher. */
    DaemonBase()
    {
        auto callback = transport::MsgDispatcher::CallbackType::create<decltype(&ReceiveSdMessage), &ReceiveSdMessage>(
            *this);
        auto ret = transport::Runtime::GetDispatcher().registerCbk(sd::SdPort, callback);
        if (ret != ReturnCode::kOk)
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                               "Could not register SdPort at MsgDispatcher!",
                                               ret);
        }

        procRegServer_.registerConnectionRequestCmd(
            proc_reg::Server::ConnectionRequestCmd::create<decltype(&DaemonBase::onConnectionRequest),
                                                           &DaemonBase::onConnectionRequest>(*this));
        procRegServer_.registerDisconnectNotificationCmd(
            proc_reg::Server::DisconnectNotificationCmd::create<decltype(&DaemonBase::onDisconnectNotification),
                                                                &DaemonBase::onDisconnectNotification>(*this));
    }

    /** @brief Copy constructor not allowed. */
    DaemonBase(const DaemonBase&) = delete;

    /** @brief Move constructor not allowed. */
    DaemonBase(DaemonBase&&) = delete;

    /** @brief Copy assignment operator not allowed. */
    DaemonBase& operator=(const DaemonBase&) = delete;

    /** @brief Move assignment operator not allowed. */
    DaemonBase& operator=(DaemonBase&&) = delete;

    /** @brief Run the daemon application. */
    void start()
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_INFO() << "Starting." ;
        // clang-format on
        // Read the allocation mode for the listener threads
        readThreadAllocationMode();
        if (preallocateListenerThreads_)
        {
            for (size_t i = 0U; i < procRegistry_.capacity(); i++)
            {
                procRegistry_.at(i)->listener.start();
            }
        }
        procRegServer_.start();
    }

    /** @brief Stop the daemon. */
    void stop()
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_INFO() << "Stopping." ;
        // clang-format on
        procRegServer_.stop();
        stopListenerThreads();
    }

protected:
    /** @brief Destructor with deregistration at the MsgDispatcher. */
    ~DaemonBase()
    {
        transport::Runtime::GetDispatcher().unregisterCbk(sd::SdPort);
    }

    /**
     * @brief Helper method to process a process disconnect.
     */
    // clang-format off
    // RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Nested conditionals required by architecture.", true)
    // clang-format on
    virtual void processProcDisconnect(ProcEntry& disconnectedProc)
    {
        // Check whether we have already done the disconnection, as it could come from two sources
        // (the proc itself and the proc_reg server).
        // HINT:
        // Shutdown messages by clients deactivated to have a single source of information
        // if (disconnectedProc->state == ProcEntry::State::kRunning)
        // {
        auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::SocketOfflineNotification>(
            static_cast<ProcSocketId>(0U));
        auto& notification = serverMsg.payload().get<sd::ServerMsgs::SocketOfflineNotification>();

        // ProcEntry state
        disconnectedProc.state          = ProcEntry::State::kTerminated;
        disconnectedProc.pid            = -1;
        disconnectedProc.threadsCounter = 0U;

        // After the discussions from Story 18063, for now we can still listen
        // on the socket even if the process is dead.
        // disconnectedProc->listener.stop();

        // Set the correct state for all of the providers/users that are belonging to the disconnected process.
        // We dont need to send any notifications to other processes other than SocketOfflineNotification.
        updateStatusDisconnect(&disconnectedProc);

        // Send notifications to other processes
        for (auto& procEntry : procRegistry_)
        {
            auto procSocketPair = procSocketRegistry_.find({&procEntry, &disconnectedProc});
            if (procSocketPair != nullptr)
            {
                if (procSocketPair->procs.p0 == &disconnectedProc)
                {
                    procSocketPair->socket.setTxDirtyFlag(true);
                    procSocketPair->procs.p0ConnectionState = ProcEntryPair::ConnectionState::kNotConnected;
                }

                if (procSocketPair->procs.p1 == &disconnectedProc)
                {
                    procSocketPair->socket.setRxDirtyFlag(true);
                    procSocketPair->procs.p1ConnectionState = ProcEntryPair::ConnectionState::kNotConnected;
                }

                if (procEntry.state != ProcEntry::State::kTerminated)
                {
                    notification.socketId = procSocketPair->socketId;
                    static_cast<void>(sendAndHandleErrors(procEntry.socket, serverMsg));
                }
                else
                {
                    // Both processes have been terminated.
                    // We need to reset the flags to the initial state and clear the context associated to the procs.
                    procSocketPair->socket.setTxDirtyFlag(false);
                    procSocketPair->socket.setRxDirtyFlag(false);
                    for (auto& context : contexts_)
                    {
                        if (!context.isFree && context.procSocketEntry == procSocketPair)
                        {
                            context.isFree = true;
                        }
                    }
                }
            }
        }
    }

    /**
     * @brief Check if a request for registering a provider is granted. The method has to be overriden in a subclass.
     *
     * @param uid        The UID of the provider
     * @param providerId The provider id of the request
     * @return true      If provider request is granted
     * @return false     Otherwise
     */
    virtual bool checkRegisterProviderRequestGranted(uid_t uid, pipc::session::ProviderId providerId) = 0;

    /**
     * @brief Check if a request for registering a user is granted. The method has to be overriden in a subclass.
     *
     * @param uid        The UID of the user
     * @param providerId The provider id of the request
     * @return true      If user request is granted
     * @return false     Otherwise
     */
    virtual bool checkRegisterUserRequestGranted(uid_t uid, pipc::session::ProviderId providerId) = 0;

private:
    /** @brief Helper function to send a message. */
    static ReturnCode sendAndHandleErrors(network::Socket& socket, const transport::Datagram<sd::ServerMsg>& msg)
    {
        auto ret = socket.trySend(msg);
        if (ret != ReturnCode::kOk)
        {
            // Send was not successful. What to do ?
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Could not send a message to a client!" ;
            // clang-format on
        }
        return ret;
    }

    /** @brief Function to process a connection request. */
    void onConnectionRequest(proc_reg::ClientInfo clientInfo, proc_reg::ServerMsg& reply)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(registryMutex_);
        // clang-format on
        reply.id = proc_reg::ServerMsg::Id::kRegisterDeny;

        // Check whether the proc's pid is already in use
        for (auto& proc : procRegistry_)
        {
            if (proc.pid == clientInfo.pid)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "Couldn't register " << clientInfo.procIdentifier << ", pid " << clientInfo.pid
                                 << " is already registered." ;
                // clang-format on
                return;
            }
        }

        bool created    = false;
        ProcEntry* proc = procRegistry_.get(pipc::utils::StringView{clientInfo.procIdentifier}, created);
        if (!proc)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Couldn't register " << clientInfo.procIdentifier << ", proc registry is full.";
            // clang-format on
            return;
        }

        // Check whether the identifier is used by a running process
        if (proc->state != ProcEntry::State::kTerminated)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Couldn't register " << clientInfo.procIdentifier << ", identifier is already in use.";
            // clang-format on
            return;
        }

        // Check whether the UID of the proc matches to before
        if (!proc->setAccessPermission(clientInfo.uid, created))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Couldn't register " << clientInfo.procIdentifier << ", UID is inconsistent.";
            // clang-format on
            return;
        }

        if (created && !preallocateListenerThreads_)
        {
            proc->listener.start();
        }
        // Reset the proc rx channel of the SD socket.
        proc->socket.resetTxChannel();
        proc->socket.setPeerUID(clientInfo.uid);
        proc->state  = ProcEntry::State::kRunning;
        proc->pid    = clientInfo.pid;
        reply.id     = proc_reg::ServerMsg::Id::kRegisterAck;
        reply.nodeId = proc->socket.getNodeId();
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_INFO() << "Assigning " << clientInfo.procIdentifier << " (UID " << clientInfo.uid << ") to Node Id "
                        << static_cast<unsigned int>(proc->socket.getNodeId()) ;
        // clang-format on
    }

    /** @brief Function to process a shutdown notification from proc_reg. */
    void onDisconnectNotification(int pid)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(registryMutex_);
        // clang-format on
        for (auto& procEntry : procRegistry_)
        {
            if (procEntry.pid == pid)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_DEBUG() << "Processing shutdown of proc " << procEntry.name << "." ;
                // clang-format on
                processProcDisconnect(procEntry);
                break;
            }
        }
    }

    /**
     * @brief Function wrapper to receive a SD message.
     */
    static void ReceiveSdMessage(DaemonBase& obj, SdSocket& socket, transport::Datagram<sd::ClientMsgs::Container>& msg)
    {
        obj.receiveSdMessage(socket, msg);
    }

    /**
     * @brief Function to receive a SD message.
     */
    void receiveSdMessage(SdSocket& socket, transport::Datagram<sd::ClientMsgs::Container>& msg)
    {
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
            std::lock_guard<std::mutex> lk(registryMutex_);
            // clang-format on
            if (socket.getProcEntry().state == ProcEntry::State::kTerminated)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_WARN() << "Received message from a terminated process! Process = "
                                << socket.getProcEntry().name ;
                // clang-format on
                return;
            }
        }

        auto& clientMsg = msg.payload();
        sd::ClientMsgs::Type type{static_cast<sd::ClientMsgs::Type>(clientMsg.index())};
        switch (type)
        {
        case sd::ClientMsgs::Type::kRegisterProviderRequest:
        {
            receiveRegisterProviderRequest(socket, clientMsg.get<sd::ClientMsgs::RegisterProviderRequest>());
            break;
        }
        case sd::ClientMsgs::Type::kRegisterUserRequest:
        {
            receiveRegisterUserRequest(socket, clientMsg.get<sd::ClientMsgs::RegisterUserRequest>());
            break;
        }
        case sd::ClientMsgs::Type::kStopFindProviderNotification:
        {
            receiveStopFindProviderNotification(socket, clientMsg.get<sd::ClientMsgs::StopFindProviderNotification>());
            break;
        }
        case sd::ClientMsgs::Type::kUnregisterProviderNotification:
        {
            receiveUnregisterProviderNotification(clientMsg.get<sd::ClientMsgs::UnregisterProviderNotification>());
            break;
        }
        case sd::ClientMsgs::Type::kStartOfferNotification:
        {
            receiveStartOfferNotification(clientMsg.get<sd::ClientMsgs::StartOfferNotification>());
            break;
        }
        case sd::ClientMsgs::Type::kStopOfferNotification:
        {
            receiveStopOfferNotification(clientMsg.get<sd::ClientMsgs::StopOfferNotification>());
            break;
        }
        // HINT:
        // Shutdown messages by clients deactivated to have a single source of information
        // case sd::ClientMsgs::kShutDownNotification:
        // {
        //     receiveShutDownNotification(socket);
        //     break;
        // }
        case sd::ClientMsgs::Type::kUnregisterUserNotification:
        {
            receiveUnregisterUserNotification(socket, clientMsg.get<sd::ClientMsgs::UnregisterUserNotification>());
            break;
        }
        case sd::ClientMsgs::Type::kSyncIndication:
        {
            receiveSyncIndication(socket);
            break;
        }
        case sd::ClientMsgs::Type::kThreadPoolSizeNotification:
        {
            receiveThreadPoolSizeNotification(socket, clientMsg.get<sd::ClientMsgs::ThreadPoolSizeNotification>());
            break;
        }
        case sd::ClientMsgs::Type::kSocketOfflineCompleteNotification:
        {
            receiveSocketOfflineCompleteNotification(clientMsg.get<sd::ClientMsgs::SocketOfflineCompleteNotification>());
            break;
        }
        default:
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Unknown ClientMsg with index: " << clientMsg.index() ;
            // clang-format on
            break;
        }
        }
    }

    /**
     * @brief Method that will be called in case of Register Provider Request.
     */
    void receiveRegisterProviderRequest(SdSocket& socket, const sd::ClientMsgs::RegisterProviderRequest& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Received RegisterProviderRequest msg for ProviderId " << msg.providerId.toString()
                         << " from " << socket.getProcEntry().name << "." ;
        // clang-format on

        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk{registryMutex_};
        // clang-format on
        SdEntry* sdEntry{nullptr};
        auto replyCode{ReturnCode::kOk};

        if (!checkRegisterProviderRequestGranted(socket.getPeerUID(), msg.providerId))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "ProviderRequest not granted for uid " << socket.getPeerUID() ;
            // clang-format on
            replyCode = ReturnCode::kSdIamGrantDenied;
        }
        else
        {
            auto& procEntry{socket.getProcEntry()};
            sdEntry = sdRegistry_.get(msg.providerId);

            if (sdEntry == nullptr)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "SD Registry full!" ;
                // clang-format on
                replyCode = ReturnCode::kSdRegistryFull;
            }
            else if (sdEntry->state == SdEntry::State::kRegistered)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "Provider Id already registered!" ;
                // clang-format on
                replyCode = ReturnCode::kSdAlreadyRegistered;
            }
            else
            {
                auto segmentCreateRet{createProviderSegment(msg, sdEntry->provider, procEntry.uid)};
                if (segmentCreateRet != ReturnCode::kOk)
                {
                    replyCode = segmentCreateRet;
                }

                if (replyCode == ReturnCode::kOk)
                {
                    sdEntry->providerId    = msg.providerId;
                    sdEntry->provider.port = msg.providerPort;
                    sdEntry->provider.proc = &procEntry;
                    sdEntry->state         = SdEntry::State::kRegistered;
                    // clang-format off
                    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                    PIPC_LOG_DEBUG() << "Added SdRegistry entry with port " << msg.providerPort << "." ;
                    // clang-format on
                }
            }
        }

        sendRegisterProviderReply(socket, sdEntry, msg.providerId, replyCode);
    }

    /**
     * @brief Method that will be called in case of Start Find Provider Request.
     */
    void receiveRegisterUserRequest(SdSocket& socket, const sd::ClientMsgs::RegisterUserRequest& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Received RegisterUserRequest msg for ProviderId " << msg.providerId.toString() << " from "
                         << socket.getProcEntry().name << "." ;
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(registryMutex_);
        // clang-format on
        SdEntry* sdEntry  = nullptr;
        auto replyCode    = ReturnCode::kOk;
        SdUserEntry* user = nullptr;

        if (!checkRegisterUserRequestGranted(socket.getPeerUID(), msg.providerId))
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "UserRequest not granted for uid " << socket.getPeerUID() ;
            // clang-format on
            replyCode = ReturnCode::kSdIamGrantDenied;
        }
        else
        {
            auto& procEntry = socket.getProcEntry();
            sdEntry         = sdRegistry_.get(msg.providerId);

            if (sdEntry == nullptr)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "SD Registry full!" ;
                // clang-format on
                replyCode = ReturnCode::kSdRegistryFull;
            }
            else
            {
                user = sdEntry->userProcs.get(&procEntry);

                if (user == nullptr)
                {
                    // clang-format off
                    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                    PIPC_LOG_ERROR() << "Max number of users has been reached!" ;
                    // clang-format on
                    replyCode = ReturnCode::kSdRegistryFull;
                }
                else
                {
                    auto segmentCreateRet = createUserSegment(msg, *sdEntry, *user, socket.getNodeId(), procEntry.uid);
                    replyCode             = segmentCreateRet;
                }

                if (replyCode == ReturnCode::kOk)
                {
                    user->isPending    = true;
                    user->isRegistered = true;
                }
            }
        }
        sendRegisterUserReply(socket, sdEntry, user, msg.providerId, replyCode);
    }

    /**
     * @brief Method that will be called in case of Stop Find Provider Notification.
     */
    void receiveStopFindProviderNotification(SdSocket& socket, const sd::ClientMsgs::StopFindProviderNotification& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Received StopFindProviderNotification msg for ProviderId " << msg.providerId.toString()
                         << "." ;
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(registryMutex_);
        // clang-format on
        auto sdEntry = sdRegistry_.find(msg.providerId);
        if (sdEntry != nullptr)
        {
            auto user = sdEntry->userProcs.find(&socket.getProcEntry());
            if (user != nullptr)
            {
                user->isRegistered = false;
                user->isPending    = false;
            }
        }
    }

    /**
     * @brief Method that will be called in case of Unregister Provider Notification.
     */
    void receiveUnregisterProviderNotification(const sd::ClientMsgs::UnregisterProviderNotification& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Received UnregisterProviderNotification msg for ProviderId " << msg.providerId.toString()
                         << "." ;
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(registryMutex_);
        // clang-format on
        auto sdEntry = sdRegistry_.find(msg.providerId);
        if (sdEntry && (sdEntry->state == SdEntry::State::kRegistered))
        {
            sdEntry->state = SdEntry::State::kReserved;
            if (sdEntry->provider.segmentIdx != InvalidSegmentIdx)
            {
                segments_.free(sdEntry->provider.segmentIdx);
                sdEntry->provider.segmentIdx = InvalidSegmentIdx;
            }

            for (auto& user : sdEntry->userProcs)
            {
                if (user.isRegistered)
                {
                    user.isPending = true;
                }
            }

            if (sdEntry->provider.isOffering)
            {
                sdEntry->provider.isOffering = false;
                sendProviderOfflineNotifications(*sdEntry);
            }
        }
    }

    /**
     * @brief Method that will be called in case of Unregister User Notification.
     */
    void receiveUnregisterUserNotification(SdSocket& socket, const sd::ClientMsgs::UnregisterUserNotification& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Received UnregisterUserNotification msg for ProviderId: " << msg.providerId.toString()
                         << "." ;
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(registryMutex_);
        // clang-format on
        auto sdEntry = sdRegistry_.find(msg.providerId);

        if (EXPECT_UNLIKELY(sdEntry == nullptr))
        {
            PIPC_LOG_ERROR() << "Received UnregisterUserNotification msg but could not find the providerId "
                             << msg.providerId.toString() << " in the sdRegistry.";
            return;
        }

        utils::FixedString<64U> path{PIPC_BASE_DIR};
        path += msg.providerId.toString(static_cast<uint16_t>(socket.getNodeId()), msg.segmentSuffix);
        for (auto& userSegment : sdEntry->userSegments)
        {
            if (userSegment.segmentIdx != InvalidSegmentIdx)
            {
                auto& segment = segments_[userSegment.segmentIdx];
                if (segment.getPath() == path)
                {
                    segments_.free(userSegment.segmentIdx);
                    userSegment.segmentIdx = InvalidSegmentIdx;
                    break;
                }
            }
        }
    }

    /**
     * @brief Method that will be called in case of Sync Indication.
     */
    static void receiveSyncIndication(SdSocket& socket)
    {
        auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::SyncAcknowledge>();
        static_cast<void>(sendAndHandleErrors(socket, serverMsg));
    }

    /**
     * @brief Method that will be called in case of ThreadPool Size Notification.
     */
    void receiveThreadPoolSizeNotification(SdSocket& socket, const sd::ClientMsgs::ThreadPoolSizeNotification& msg)
    {
        std::lock_guard<std::mutex> lk(registryMutex_);
        ProcEntry* procEntry = procRegistry_.find(socket.getProcEntry().getKey());
        if (procEntry)
        {
            procEntry->setThreadPoolSize(msg.threadPoolSize);
        }
        else
        {
            PIPC_LOG_ERROR() << "Proc entry was not found!";
        }
    }

    /**
     * @brief Method that handles SocketOfflineComplete notification.
     */
    void receiveSocketOfflineCompleteNotification(const sd::ClientMsgs::SocketOfflineCompleteNotification& msg)
    {
        PIPC_LOG_DEBUG() << "Received SocketOfflineCompleteNotification for socketId " << msg.socketId << ".";
        std::lock_guard<std::mutex> lk(registryMutex_);
        for (auto& context : contexts_)
        {
            if (!context.isFree && context.procSocketEntry->socketId == msg.socketId)
            {
                // Connect the procs only if the states have not changed in the mean time.
                if (context.sdEntry->state == SdEntry::State::kRegistered && context.sdUserEntry->isRegistered)
                {
                    connectProcs(*context.procSocketEntry, *context.sdEntry, *context.sdUserEntry, false);
                }
                context.isFree = true;
            }
        }
    }

    /**
     * @brief Method that will be called in case of Start Offer Notification.
     */
    void receiveStartOfferNotification(const sd::ClientMsgs::StartOfferNotification& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Received StartOfferNotification msg for ProviderId " << msg.providerId.toString() << ".";
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(registryMutex_);
        // clang-format on
        auto sdEntry = sdRegistry_.find(msg.providerId);
        if (sdEntry && (sdEntry->state == SdEntry::State::kRegistered) && !sdEntry->provider.isOffering)
        {
            sdEntry->provider.isOffering = true;
            for (auto& user : sdEntry->userProcs)
            {
                if (user.isRegistered && user.isPending)
                {
                    sendProviderOnlineNotification(*sdEntry, user);
                }
            }
        }
    }

    /**
     * @brief Method that will be called in case of Stop Offer Notification.
     */
    void receiveStopOfferNotification(const sd::ClientMsgs::StopOfferNotification& msg)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Received StopOfferNotification msg for ProviderId " << msg.providerId.toString() << ".";
        // clang-format on
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<std::mutex> lk(registryMutex_);
        // clang-format on
        auto sdEntry = sdRegistry_.find(msg.providerId);
        if (sdEntry && (sdEntry->state == SdEntry::State::kRegistered) && sdEntry->provider.isOffering)
        {
            sdEntry->provider.isOffering = false;
            sendProviderOfflineNotifications(*sdEntry);
        }
    }

    /**
     * @brief Method that will be called in case of Shut Down Notification.
     */
    // HINT:
    // Shutdown messages by clients deactivated to have a single source of information
    // void receiveShutDownNotification(SdSocket& socket)
    // {
    //     PIPC_LOG_DEBUG() << "Received ShutDownNotification msg for socket " << socket.getProcEntry().name << "."
    //                      ;
    //     // Deactivated to have only one mechanism to handle process shut down
    //     auto* disconnectedProc = const_cast<ProcEntry*>(&socket.getProcEntry());
    //     processProcDisconnect(disconnectedProc);
    // }

    /**
     * @brief Helper method to process pending registrations.
     *
     * This method is called after a new provider has been registered or
     * after a user has been registered and the provider is already registered.
     */
    void processPendingUser(SdEntry& sdEntry, SdUserEntry& user)
    {
        auto& provider = sdEntry.provider;

        auto procSocketEntry = procSocketRegistry_.get({provider.proc, user.proc});
        if (!procSocketEntry)
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Couldn't allocate proc socket!" ;
            // clang-format on
            return;
        }

        if (provider.segmentIdx != InvalidSegmentIdx)
        {
            auto ret = segments_[provider.segmentIdx].addPermissionEntry(user.proc->uid, Permission::kRead);
            if (EXPECT_UNLIKELY(!ret))
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                    "Permission was not added!",
                                    ReturnCode::kSdFailToAddPermission);
                // clang-format on
            }
        }

        for (auto& userSegment : sdEntry.userSegments)
        {
            if ((userSegment.proc == user.proc) && (userSegment.segmentIdx != InvalidSegmentIdx))
            {
                auto ret = segments_[userSegment.segmentIdx].addPermissionEntry(provider.proc->uid,
                                                                                Permission::kReadWrite);
                if (EXPECT_UNLIKELY(!ret))
                {
                    // clang-format off
                    // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                    utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                    "Permission was not added!",
                                    ReturnCode::kSdFailToAddPermission);
                    // clang-format on
                }
            }
        }

        connectProcs(*procSocketEntry, sdEntry, user, true);
    }

    // clang-format off
    // RULECHECKER_comment(6, 1, check_max_control_nesting_depth, "Nested conditionals required by architecture.", true);
    // RULECHECKER_comment(5, 1, check_max_parameters, "Parameters cannot be grouped together.", true);
    // clang-format on
    /**
     * @brief Connects two procs if they are not already connected.
     */
    void connectProcs(ProcSocketEntry& procSocketEntry, SdEntry& sdEntry, SdUserEntry& user, bool saveContext)
    {
        // Send connect messages
        if ((procSocketEntry.procs.p0ConnectionState == ProcEntryPair::ConnectionState::kNotConnected)
            || (procSocketEntry.procs.p1ConnectionState == ProcEntryPair::ConnectionState::kNotConnected))
        {
            // Check if the procs has listener threads available
            if ((procSocketEntry.procs.p0ConnectionState == ProcEntryPair::ConnectionState::kNotConnected
                 && !procSocketEntry.procs.p0->hasConnectionThreadAvailable())
                || (procSocketEntry.procs.p1ConnectionState == ProcEntryPair::ConnectionState::kNotConnected
                    && !procSocketEntry.procs.p1->hasConnectionThreadAvailable()))
            {
                PIPC_LOG_ERROR() << "Process " << user.proc->name << ", pid " << user.proc->pid
                                 << " violates the limit of connection threads";
                auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::ConnectionRefusedNotification>();
                static_cast<void>(sendAndHandleErrors(user.proc->socket, serverMsg));
                return;
            }

            // TODO: Get rid of cast
            auto serverMsg
                = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::SocketOnlineNotification>(static_cast<uid_t>(-1),
                                                                                           procSocketEntry.socketId,
                                                                                           static_cast<network::NodeId>(
                                                                                               0U),
                                                                                           ConnectionMode::kStraight);
            auto& connectNotification = serverMsg.payload().get<sd::ServerMsgs::SocketOnlineNotification>();

            // Send the notification to the other process only if the processes from the pair are different
            if (procSocketEntry.procs.p0 != procSocketEntry.procs.p1)
            {
                if (procSocketEntry.procs.p0ConnectionState == ProcEntryPair::ConnectionState::kNotConnected)
                {
                    // Check if the RX channel of p0 can be reset. If it cant, save the context and retry connection
                    // once we get the receiveSocketOfflineCompleteNotification
                    // p0 RX channel == TX Channel from daemon perspective.
                    if (!procSocketEntry.socket.isTxDirty())
                    {
                        procSocketEntry.socket.resetTxChannel();
                    }
                    else if (saveContext)
                    {
                        saveConnectContext(procSocketEntry, sdEntry, user);
                        return;
                    }
                    else
                    {
                        PIPC_LOG_ERROR() << "Failed to reset tx channel for socketId: " << procSocketEntry.socketId;
                        return;
                    }
                }
                if (procSocketEntry.procs.p1ConnectionState == ProcEntryPair::ConnectionState::kNotConnected)
                {
                    // Check if the RX channel of p1 can be reset. If it cant, save the context and retry connection
                    // once we get the receiveSocketOfflineCompleteNotification
                    // p1 RX channel == RX Channel from daemon perspective.
                    if (!procSocketEntry.socket.isRxDirty())
                    {
                        procSocketEntry.socket.resetRxChannel();
                    }
                    else if (saveContext)
                    {
                        saveConnectContext(procSocketEntry, sdEntry, user);
                        return;
                    }
                    else
                    {
                        PIPC_LOG_ERROR() << "Failed to reset rx channel for socketId: " << procSocketEntry.socketId;
                        return;
                    }
                }
                // TODO: Check nodeId return value
                connectNotification.connectionMode = ConnectionMode::kStraight;
                connectNotification.nodeId         = procSocketEntry.procs.p1->socket.getNodeId();
                connectNotification.peerUID        = procSocketEntry.procs.p1->uid;
                static_cast<void>(sendAndHandleErrors(procSocketEntry.procs.p0->socket, serverMsg));
                if (procSocketEntry.procs.p0ConnectionState == ProcEntryPair::ConnectionState::kNotConnected)
                {
                    procSocketEntry.procs.p0ConnectionState = ProcEntryPair::ConnectionState::kConnected;
                    procSocketEntry.procs.p0->threadsCounter++;
                }

                connectNotification.connectionMode = ConnectionMode::kCrossover;
                connectNotification.nodeId         = procSocketEntry.procs.p0->socket.getNodeId();
                connectNotification.peerUID        = procSocketEntry.procs.p0->uid;
                static_cast<void>(sendAndHandleErrors(procSocketEntry.procs.p1->socket, serverMsg));
                if (procSocketEntry.procs.p1ConnectionState == ProcEntryPair::ConnectionState::kNotConnected)
                {
                    procSocketEntry.procs.p1ConnectionState = ProcEntryPair::ConnectionState::kConnected;
                    procSocketEntry.procs.p1->threadsCounter++;
                }
            }
            else
            {
                // We can directly reset the channels in case of kLoopBack.
                procSocketEntry.socket.resetTxChannel();
                procSocketEntry.socket.resetRxChannel();
                connectNotification.connectionMode = ConnectionMode::kLoopBack;
                connectNotification.nodeId         = procSocketEntry.procs.p0->socket.getNodeId();
                connectNotification.peerUID        = procSocketEntry.procs.p0->uid;
                static_cast<void>(sendAndHandleErrors(procSocketEntry.procs.p0->socket, serverMsg));
                procSocketEntry.procs.p0ConnectionState = ProcEntryPair::ConnectionState::kConnected;
                procSocketEntry.procs.p1ConnectionState = ProcEntryPair::ConnectionState::kConnected;
                procSocketEntry.procs.p0->threadsCounter++;
            }
        }
        if (sdEntry.provider.isOffering)
        {
            sendProviderOnlineNotification(sdEntry, user);
        }
    }

    /**
     * @brief Saves the context if the procs cannot be connected at the current time.
     */
    // clang-format off
    // RULECHECKER_comment(2, 1, check_max_parameters, "Procedure saveConnectContext() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
    void saveConnectContext(ProcSocketEntry& procSocketEntry, SdEntry& sdEntry, SdUserEntry& user)
    {
        ContextReturnCode ret = contexts_.add(&procSocketEntry, &sdEntry, &user);
        if (ret != ContextReturnCode::kOk)
        {
            PIPC_LOG_ERROR() << "Failed to save context! Error: " << static_cast<uint32_t>(ret)
                             << " ProviderId: " << sdEntry.providerId.toString();
        }
    }

    /**
     * @brief Helper method to send Provider Online Notification to a user.
     */
    void sendProviderOnlineNotification(SdEntry& sdEntry, SdUserEntry& user)
    {
        ProcSocketEntry* procSocket = procSocketRegistry_.find({sdEntry.provider.proc, user.proc});
        if (procSocket != nullptr)
        {
            // Only send ProviderOnlineNotification if both procs are connected.
            // If they are not connected, then we need to wait for receiveSocketOfflineCompleteNotification
            // which will send the ProviderOnlineNotification if the states are correct.
            if (procSocket->procs.p0ConnectionState == ProcEntryPair::ConnectionState::kNotConnected
                || procSocket->procs.p1ConnectionState == ProcEntryPair::ConnectionState::kNotConnected)
            {
                PIPC_LOG_WARN() << "Cannot send ProviderOnlineNotification because processes are not connected!";
                return;
            }
            auto serverMsg
                = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::ProviderOnlineNotification>(sdEntry.providerId,
                                                                                             sdEntry.provider.port,
                                                                                             procSocket->socketId);
            user.isPending = false;
            static_cast<void>(sendAndHandleErrors(user.proc->socket, serverMsg));
        }
        else
        {
            // Rationale: procSocket cannot be nullptr here:
            //       sendProviderOnlineNotification is private and only called in 2 locations:
            //          - in processPendingUser()
            //            the entry in procSocketRegistry_ has just been created. So procSocket will be found.
            //          - in receiveStartOfferNotification()
            //            user.isPending and user.isRegistered must be true to get here. This can only be the case if
            //            sendProviderOnlineNotification has already been called for it. So again, procSocket will be found.
            PIPC_LOG_ERROR() << "Proc socket was not found!";
        }
        return;
    }

    /**
     * @brief Helper method to send Provider Offline Notifications.
     */
    static void sendProviderOfflineNotifications(SdEntry& sdEntry)
    {
        auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::ProviderOfflineNotification>(sdEntry.providerId);

        for (auto& user : sdEntry.userProcs)
        {
            if (user.isRegistered)
            {
                user.isPending = true;
                static_cast<void>(sendAndHandleErrors(user.proc->socket, serverMsg));
            }
        }
    }

    /**
     * @brief Helper method to create a Provider segment.
     */
    // clang-format off
    // RULECHECKER_comment(2, 3, check_max_parameters, "Function createProviderSegment() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
    ReturnCode createProviderSegment(const sd::ClientMsgs::RegisterProviderRequest& msg,
                                     SdProviderEntry& provider,
                                     uid_t uid)
    {
        if (msg.segmentSize == 0UL)
        {
            return ReturnCode::kOk;
        }
        utils::FixedString<64U> path{PIPC_BASE_DIR};
        path += msg.providerId.toString();
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "Provider segment path: " << path ;
        uint16_t segmentIdx = segments_.allocate(static_cast<utils::StringView>(path), msg.segmentSize);
        // clang-format on
        if (segmentIdx != InvalidSegmentIdx)
        {
            if (!segments_[segmentIdx].addPermissionEntry(uid, Permission::kReadWrite))
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                    "Permission was not added!",
                                    ReturnCode::kSdFailToAddPermission);
                // clang-format on
                segments_.free(segmentIdx);
                return ReturnCode::kSdFailToAddPermission;
            }
            provider.segmentIdx = segmentIdx;
        }
        else
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Segment registry is full!" ;
            // clang-format on
            return ReturnCode::kSdRegistryFull;
        }
        return ReturnCode::kOk;
    }

    // clang-format off
    // RULECHECKER_comment(5, 5, check_max_parameters, "Parameters cannot be grouped together.", true);
    // clang-format on
    /**
     * @brief Helper method to create a User segment.
     */
    ReturnCode createUserSegment(const sd::ClientMsgs::RegisterUserRequest& msg,
                                 SdEntry& entry,
                                 SdUserEntry& user,
                                 network::NodeId nodeId,
                                 uid_t uid)
    {
        if (msg.segmentSize == 0UL)
        {
            return ReturnCode::kOk;
        }
        utils::FixedString<64U> path{PIPC_BASE_DIR};
        path += msg.providerId.toString(static_cast<uint16_t>(nodeId), msg.segmentSuffix);
        // clang-format off
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
        PIPC_LOG_DEBUG() << "User segment path: " << path ;
        // clang-format on

        if (checkIfUserSegmentExists(static_cast<utils::StringView>(path), entry))
        {
            return ReturnCode::kPermissionDenied;
        }

        uint16_t segmentIdx = segments_.allocate(static_cast<utils::StringView>(path), msg.segmentSize);
        if (segmentIdx != InvalidSegmentIdx)
        {
            auto userSegment = entry.userSegments.allocate(segmentIdx);
            if (userSegment == nullptr)
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                PIPC_LOG_ERROR() << "User Segment container is full!" ;
                // clang-format on
                segments_.free(segmentIdx);
                return ReturnCode::kSdRegistryFull;
            }
            auto& segment = segments_[segmentIdx];
            if (!segment.addPermissionEntry(uid, Permission::kReadWrite))
            {
                // clang-format off
                // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
                utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                    "Permission was not added!",
                                    ReturnCode::kSdFailToAddPermission);
                // clang-format on
                segments_.free(segmentIdx);
                userSegment->segmentIdx = InvalidSegmentIdx;
                return ReturnCode::kSdFailToAddPermission;
            }
            userSegment->proc = user.proc;
        }
        else
        {
            // clang-format off
            // coverity[autosar_cpp14_m0_1_9_violation:FALSE] There is the case doing nothing depending on Log Level, but this code is necessary.
            PIPC_LOG_ERROR() << "Segment registry is full!" ;
            // clang-format on
            return ReturnCode::kSdRegistryFull;
        }
        return ReturnCode::kOk;
    }

    // clang-format off
    // RULECHECKER_comment(7, 4, check_max_parameters, "Parameters cannot be grouped together.", true);
    // clang-format on
    /**
     * @brief Helper method to send replies for Provider registration.
     *
     * @note If replyCode == kOk, the parameter `sdEntry` must not be nullptr. No additional check is done here.
     */
    void sendRegisterProviderReply(SdSocket& socket,
                                   SdEntry* sdEntry,
                                   const session::ProviderId& providerId,
                                   ReturnCode replyCode)
    {
        auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::RegisterProviderReply>(providerId, replyCode);

        auto sendRet = sendAndHandleErrors(socket, serverMsg);
        if ((sendRet == ReturnCode::kOk) && (replyCode == ReturnCode::kOk) && (sdEntry != nullptr))
        {
            // In case replyCode is kOk, sdEntry shouldn't be nullptr
            for (auto& user : sdEntry->userProcs)
            {
                if (user.isRegistered && user.isPending)
                {
                    processPendingUser(*sdEntry, user);
                }
            }
        }
    }

    // clang-format off
    // RULECHECKER_comment(8, 5, check_max_parameters, "Parameters cannot be grouped together.", true);
    // clang-format on
    /**
     * @brief Helper method to send replies for RegisterUserRequest.
     *
     * @note If replyCode == kOk, the parameters `sdEntry` and `user` must not be nullptr. No additional check is done
     *       here.
     */
    void sendRegisterUserReply(SdSocket& socket,
                               SdEntry* sdEntry,
                               SdUserEntry* user,
                               const session::ProviderId& providerId,
                               ReturnCode replyCode)
    {
        auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::RegisterUserReply>(providerId, replyCode);

        auto sendRet = sendAndHandleErrors(socket, serverMsg);

        if ((sendRet == ReturnCode::kOk) && (replyCode == ReturnCode::kOk) && (sdEntry != nullptr))
        {
            // In case replyCode is kOk, sdEntry shouldn't be nullptr
            if (sdEntry->state == SdEntry::State::kFree)
            {
                sdEntry->state = SdEntry::State::kReserved;
            }
            else if (sdEntry->state == SdEntry::State::kRegistered)
            {
                // In case replyCode is kOk user shouldn't be nullptr
                processPendingUser(*sdEntry, *user);
            }
        }
    }

    /**
     * @brief Set the correct state for all of the providers/users that are belonging to the disconnected process.
     */
    void updateStatusDisconnect(ProcEntry* disconnectedProc)
    {
        for (auto& sdEntry : sdRegistry_)
        {
            if ((sdEntry.provider.proc == disconnectedProc) && (sdEntry.state == SdEntry::State::kRegistered))
            {
                for (auto& user : sdEntry.userProcs)
                {
                    if (user.isRegistered)
                    {
                        user.isPending = true;
                    }
                }
                sdEntry.provider.isOffering = false;
                sdEntry.state               = SdEntry::State::kReserved;

                uint16_t segmentIdx = sdEntry.provider.segmentIdx;
                if (segmentIdx != InvalidSegmentIdx)
                {
                    segments_.free(segmentIdx);
                    sdEntry.provider.segmentIdx = InvalidSegmentIdx;
                }
            }

            for (auto& user : sdEntry.userProcs)
            {
                if (user.proc == disconnectedProc)
                {
                    user.isRegistered = false;
                    user.isPending    = false;
                }
            }

            // clear all user segments associated to the disconnected process
            for (auto& userSegment : sdEntry.userSegments)
            {
                if (userSegment.proc == disconnectedProc && (userSegment.segmentIdx != InvalidSegmentIdx))
                {
                    segments_.free(userSegment.segmentIdx);
                    userSegment.segmentIdx = InvalidSegmentIdx;
                }
            }
        }
    }

    /** @brief Check if a user segment already exists with the given path. */
    bool checkIfUserSegmentExists(utils::StringView segmentPath, const SdEntry& entry)
    {
        for (const auto& userSegment : entry.userSegments)
        {
            if (userSegment.segmentIdx != InvalidSegmentIdx)
            {
                if (segments_[userSegment.segmentIdx].getPath() == segmentPath)
                {
                    return true;
                }
            }
        }
        return false;
    }

    /** @brief Stop the active listener threads. */
    void stopListenerThreads()
    {
        if (preallocateListenerThreads_)
        {
            for (size_t i = 0U; i < procRegistry_.capacity(); i++)
            {
                procRegistry_.at(i)->listener.stop();
            }
        }
        else
        {
            for (auto& procEntry : procRegistry_)
            {
                procEntry.listener.stop();
            }
        }
    }

    /** @brief Read the environment variable PIPC_PREALLOCATE_THREADS, which defines if the threads will be preallocated */
    void readThreadAllocationMode()
    {
        const char* envPreallocateThreads = getenv("PIPC_PREALLOCATE_THREADS");
        if (envPreallocateThreads != nullptr)
        {
            if (strcmp(envPreallocateThreads, "ON") == 0)
            {
                preallocateListenerThreads_ = true;
            }
            else if (strcmp(envPreallocateThreads, "OFF") == 0)
            {
                preallocateListenerThreads_ = false;
            }
            else
            {
                PIPC_LOG_WARN()
                    << "Unsupported value for env PIPC_PREALLOCATE_THREADS, the default value will be used.";
            }
        }
        // If the env variable is not set, the default mode will be used
    }

    /** @brief Process registry. */
    ProcRegistry procRegistry_{};
    /** @brief Socket registry. */
    ProcSocketRegistry procSocketRegistry_{};
    /** @brief Container of segments. */
    SegmentContainer<PIPC_DAEMON_MAX_SERVICE_COMPONENTS> segments_{};
    /** @brief Container of contexts. */
    ContextContainer<PIPC_DAEMON_MAX_SERVICE_COMPONENTS> contexts_{};
    /** @brief SD registry. */
    SdRegistry sdRegistry_{};
    /** @brief The ProcRegServer for handling process registration. */
    proc_reg::Server procRegServer_{};
    /**
     * @brief Mutex for registry access.
     *
     * @remark
     * All accesses to the daemon's registries have to happen under exclusive access
     * to prevent data corruption due to race conditions.
     * Note that registry accesses can happen concurrently, since each process is handled
     * by a dedicated listener thread.
     */
    std::mutex registryMutex_{};
    /** @brief Toggle to preallocate listener threads. */
    bool preallocateListenerThreads_{PIPC_PREALLOCATE_LISTENER_THREADS};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_DAEMONBASE_HPP
