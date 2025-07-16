/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_DAEMON_HPP
#define PIPC_DAEMON_HPP

#include "ProcRegistry.hpp"
#include "ProcSocketRegistry.hpp"
#include "SdRegistry.hpp"
#include "SdSocket.hpp"
#include "pipc/Logger.hpp"
#include "pipc/proc_reg/Server.hpp"
#include "pipc/sd/ClientMsg.hpp"
#include "pipc/sd/ServerMsg.hpp"

#include <memory>
#include <mutex>
#include <thread>

namespace pipc
{
namespace daemon
{
/**
 * @brief The daemon's main class.
 */
class Daemon
{
    using Permission     = utils::Permission;
    using ConnectionMode = pimp::ConnectionMode;

public:
    /** @brief Constructor with registration at the MsgDispatcher. */
    Daemon()
    {
        auto ret = transport::Runtime::GetDispatcher().registerCbk(sd::SdPort, &ReceiveSdMessage, *this);
        if (ret != ReturnCode::kOk)
        {
            utils::ErrorHandler::CriticalError(utils::ErrorType::kGeneral,
                                               "Could not register SdPort at MsgDispatcher!",
                                               ret);
        }

        procRegServer_.registerConnectionRequestCmd(
            proc_reg::Server::ConnectionRequestCmd::Create<Daemon, &Daemon::onConnectionRequest>(this));
        procRegServer_.registerDisconnectNotificationCmd(
            proc_reg::Server::DisconnectNotificationCmd::Create<Daemon, &Daemon::onDisconnectNotification>(this));
    }

    /** @brief Destructor with deregistration at the MsgDispatcher. */
    ~Daemon()
    {
        transport::Runtime::GetDispatcher().unregisterCbk(sd::SdPort);
    }

    /** @brief Run the daemon application. */
    void start()
    {
        PIPC_LOG_INFO() << "Starting." << std::endl;
        procRegServer_.start();
    }

    /** @brief Stop the daemon. */
    void stop()
    {
        PIPC_LOG_INFO() << "Stopping." << std::endl;
        procRegServer_.stop();
        for (auto& procEntry : procRegistry_)
        {
            procEntry.listener.stop();
        }
    }

protected:
    /**
     * @brief Helper method to process a process disconnect.
     */
    virtual void processProcDisconnect(ProcEntry* disconnectedProc)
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
        disconnectedProc->state = ProcEntry::State::kTerminated;
        disconnectedProc->pid   = -1;

        // After the discussions from Story 18063, for now we can still listen
        // on the socket even if the process is dead.
        // disconnectedProc->listener.stop();

        // Set the correct state for all of the providers/users that are belonging to the disconnected process.
        // We dont need to send any notifications to other processes other than SocketOfflineNotification.
        for (auto sdEntry = sdRegistry_.begin(); sdEntry != sdRegistry_.end(); sdEntry++)
        {
            if (sdEntry->provider.proc == disconnectedProc && sdEntry->state == SdEntry::State::kRegistered)
            {
                for (auto user = sdEntry->users.begin(); user != sdEntry->users.end(); user++)
                {
                    if (user->isRegistered)
                    {
                        user->isPending = true;
                    }
                }
                sdEntry->provider.isOffering = false;
                sdEntry->state               = SdEntry::State::kReserved;

                if (sdEntry->provider.segment.hasValue())
                {
                    if (!sdEntry->provider.segment.closeAndUnlink())
                    {
                        PIPC_LOG_ERROR() << "processProcDisconnect: error closeAndUnlink segment of ProviderId: "
                                         << sdEntry->providerId.toString() << " - errno: " << errno << std::endl;
                    }
                }
            }

            for (auto user = sdEntry->users.begin(); user != sdEntry->users.end(); user++)
            {
                if (user->proc == disconnectedProc)
                {
                    user->isRegistered = false;
                    user->isPending    = false;
                }
            }

            // clear all user segments associated to the disconnected process
            for (auto userSegment = sdEntry->userSegments.begin(); userSegment != sdEntry->userSegments.end();
                 userSegment++)
            {
                if (userSegment->proc == disconnectedProc && userSegment->segment.hasValue())
                {
                    if (!userSegment->segment.closeAndUnlink())
                    {
                        PIPC_LOG_ERROR() << "processProcDisconnect: error closeAndUnlink segment of ProviderId: "
                                         << sdEntry->providerId.toString() << " - path: " << userSegment->segmentName
                                         << " - errno: " << errno << std::endl;
                    }
                }
            }
        }

        // Send notifications to other processes
        for (auto procEntry = procRegistry_.begin(); procEntry != procRegistry_.end(); procEntry++)
        {
            auto procSocketPair = procSocketRegistry_.find({procEntry, disconnectedProc});
            if (procSocketPair)
            {
                if (procSocketPair->procs.p0 == disconnectedProc)
                {
                    procSocketPair->procs.p0ConnectionState = ProcEntryPair::ConnectionState::kNotConnected;
                }

                if (procSocketPair->procs.p1 == disconnectedProc)
                {
                    procSocketPair->procs.p1ConnectionState = ProcEntryPair::ConnectionState::kNotConnected;
                }

                if (procEntry->state != ProcEntry::State::kTerminated)
                {
                    notification.socketId = procSocketPair->socketId;
                    send(procEntry->socket, serverMsg);
                }
            }
        }
    }

private:
    /** @brief Helper function to send a message. */
    ReturnCode send(network::Socket& socket, const transport::Datagram<sd::ServerMsg>& msg)
    {
        auto ret = socket.trySend(msg);
        if (ret != ReturnCode::kOk)
        {
            // Send was not succesful. What to do ?
            PIPC_LOG_FATAL() << "Could not send a message to a client!" << std::endl;
        }
        return ret;
    }

    /** @brief Function to process a connection request. */
    void onConnectionRequest(const proc_reg::ClientInfo& clientInfo, proc_reg::ServerMsg& reply)
    {
        std::lock_guard<std::mutex> lk(registryMutex_);
        reply.id = proc_reg::ServerMsg::Id::kRegisterDeny;

        // Check whether the proc's pid is already in use
        for (auto& proc : procRegistry_)
        {
            if (proc.pid == clientInfo.pid)
            {
                PIPC_LOG_ERROR() << "Couldn't register " << clientInfo.procIdentifier << ", pid " << clientInfo.pid
                                 << " is already registered." << std::endl;
                return;
            }
        }

        bool created    = false;
        ProcEntry* proc = procRegistry_.get(clientInfo.procIdentifier, created);
        if (!proc)
        {
            PIPC_LOG_ERROR() << "Couldn't register " << clientInfo.procIdentifier << ", proc registry is full."
                             << std::endl;
            return;
        }

        // Check whether the identifier is used by a running process
        if (proc->state != ProcEntry::State::kTerminated)
        {
            PIPC_LOG_ERROR() << "Couldn't register " << clientInfo.procIdentifier << ", identifier is already in use."
                             << std::endl;
            return;
        }

        // Check whether the UID of the proc matches to before
        if (!proc->setAccessPermission(clientInfo.uid, created))
        {
            PIPC_LOG_ERROR() << "Couldn't register " << clientInfo.procIdentifier << ", UID is inconsistent."
                             << std::endl;
            return;
        }

        if (created)
        {
            proc->listener.start();
        }
        proc->state  = ProcEntry::State::kRunning;
        proc->pid    = clientInfo.pid;
        reply.id     = proc_reg::ServerMsg::Id::kRegisterAck;
        reply.nodeId = proc->socket.getNodeId();
        PIPC_LOG_INFO() << "Assigning " << clientInfo.procIdentifier << " (UID " << clientInfo.uid << ") to Node Id "
                        << proc->socket.getNodeId() << std::endl;
    }

    /** @brief Function to process a shutdown notification from proc_reg. */
    void onDisconnectNotification(int pid)
    {
        std::lock_guard<std::mutex> lk(registryMutex_);
        for (auto& procEntry : procRegistry_)
        {
            if (procEntry.pid == pid)
            {
                PIPC_LOG_DEBUG() << "Processing shutdown of proc " << procEntry.name << "." << std::endl;
                processProcDisconnect(&procEntry);
                break;
            }
        }
    }

    /**
     * @brief Function wrapper to receive a SD message.
     */
    static void ReceiveSdMessage(Daemon& obj, SdSocket& socket, transport::Datagram<sd::ClientMsgs::Container>* msg)
    {
        obj.receiveSdMessage(socket, *msg);
    }

    /**
     * @brief Function to receive a SD message.
     */
    void receiveSdMessage(SdSocket& socket, transport::Datagram<sd::ClientMsgs::Container>& msg)
    {
        {
            std::lock_guard<std::mutex> lk(registryMutex_);
            if (socket.getProcEntry().state == ProcEntry::State::kTerminated)
            {
                PIPC_LOG_WARN() << "Received message from a terminated process! Process = "
                                << socket.getProcEntry().name << std::endl;
                return;
            }
        }

        auto& clientMsg = msg.payload();
        switch (clientMsg.index())
        {
        case sd::ClientMsgs::kRegisterProviderRequest:
        {
            receiveRegisterProviderRequest(socket, clientMsg.get<sd::ClientMsgs::RegisterProviderRequest>());
            break;
        }
        case sd::ClientMsgs::kRegisterUserRequest:
        {
            receiveRegisterUserRequest(socket, clientMsg.get<sd::ClientMsgs::RegisterUserRequest>());
            break;
        }
        case sd::ClientMsgs::kStopFindProviderNotification:
        {
            receiveStopFindProviderNotification(socket, clientMsg.get<sd::ClientMsgs::StopFindProviderNotification>());
            break;
        }
        case sd::ClientMsgs::kUnregisterProviderNotification:
        {
            receiveUnregisterProviderNotification(clientMsg.get<sd::ClientMsgs::UnregisterProviderNotification>());
            break;
        }
        case sd::ClientMsgs::kStartOfferNotification:
        {
            receiveStartOfferNotification(clientMsg.get<sd::ClientMsgs::StartOfferNotification>());
            break;
        }
        case sd::ClientMsgs::kStopOfferNotification:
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
        case sd::ClientMsgs::kUnregisterUserNotification:
        {
            receiveUnregisterUserNotification(socket, clientMsg.get<sd::ClientMsgs::UnregisterUserNotification>());
            break;
        }
        case sd::ClientMsgs::kSyncIndication:
        {
            receiveSyncIndication(socket);
            break;
        }
        default:
        {
            PIPC_LOG_ERROR() << "Unknown ClientMsg with index: " << clientMsg.index() << std::endl;
            break;
        }
        }
    }

    /**
     * @brief Method that will be called in case of Register Provider Request.
     */
    void receiveRegisterProviderRequest(SdSocket& socket, const sd::ClientMsgs::RegisterProviderRequest& msg)
    {
        PIPC_LOG_DEBUG() << "Received RegisterProviderRequest msg for ProviderId " << msg.providerId.toString()
                         << " from " << socket.getProcEntry().name << "." << std::endl;

        std::lock_guard<std::mutex> lk(registryMutex_);
        auto& procEntry = socket.getProcEntry();
        auto sdEntry    = sdRegistry_.get(msg.providerId);
        auto replyCode  = ReturnCode::kOk;
        if (sdEntry == nullptr)
        {
            PIPC_LOG_ERROR() << "SD Registry full!" << std::endl;
            replyCode = ReturnCode::kSdRegistryFull;
        }
        else if (sdEntry->state == SdEntry::State::kRegistered)
        {
            PIPC_LOG_ERROR() << "Provider Id already registered!" << std::endl;
            replyCode = ReturnCode::kSdAlreadyRegistered;
        }
        else
        {
            auto segmentCreateRet = createProviderSegment(msg, sdEntry->provider, procEntry.uid);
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
                PIPC_LOG_DEBUG() << "Added SdRegistry entry with port " << msg.providerPort << "." << std::endl;
            }
        }
        sendRegisterProviderReply(socket, *sdEntry, msg.providerId, replyCode);
    }

    /**
     * @brief Method that will be called in case of Start Find Provider Request.
     */
    void receiveRegisterUserRequest(SdSocket& socket, const sd::ClientMsgs::RegisterUserRequest& msg)
    {
        PIPC_LOG_DEBUG() << "Received RegisterUserRequest msg for ProviderId " << msg.providerId.toString() << " from "
                         << socket.getProcEntry().name << "." << std::endl;

        std::lock_guard<std::mutex> lk(registryMutex_);
        auto& procEntry = socket.getProcEntry();
        auto sdEntry    = sdRegistry_.get(msg.providerId);
        auto replyCode  = ReturnCode::kOk;
        if (sdEntry == nullptr)
        {
            PIPC_LOG_ERROR() << "SD Registry full!" << std::endl;
            replyCode = ReturnCode::kSdRegistryFull;
        }
        else
        {
            auto user = sdEntry->users.get(&procEntry);

            if (user == nullptr)
            {
                PIPC_LOG_ERROR() << "Max number of users has been reached!" << std::endl;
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
        sendRegisterUserReply(socket, *sdEntry, msg.providerId, replyCode);
    }

    /**
     * @brief Method that will be called in case of Stop Find Provider Notification.
     */
    void receiveStopFindProviderNotification(SdSocket& socket, const sd::ClientMsgs::StopFindProviderNotification& msg)
    {
        PIPC_LOG_DEBUG() << "Received StopFindProviderNotification msg for ProviderId " << msg.providerId.toString()
                         << "." << std::endl;

        std::lock_guard<std::mutex> lk(registryMutex_);
        auto sdEntry = sdRegistry_.find(msg.providerId);
        if (sdEntry)
        {
            auto user = sdEntry->users.find(&socket.getProcEntry());
            if (user)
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
        PIPC_LOG_DEBUG() << "Received UnregisterProviderNotification msg for ProviderId " << msg.providerId.toString()
                         << "." << std::endl;

        std::lock_guard<std::mutex> lk(registryMutex_);
        auto sdEntry = sdRegistry_.find(msg.providerId);
        if (sdEntry && sdEntry->state == SdEntry::State::kRegistered)
        {
            sdEntry->state = SdEntry::State::kReserved;

            if (sdEntry->provider.segment.hasValue())
            {
                if (!sdEntry->provider.segment.closeAndUnlink())
                {
                    PIPC_LOG_ERROR() << "UnregisterUserNotification: error closeAndUnlink segment of ProviderId: "
                                     << msg.providerId.toString() << " - errno: " << errno << std::endl;
                }
            }

            for (auto user = sdEntry->users.begin(); user != sdEntry->users.end(); user++)
            {
                if (user->isRegistered)
                {
                    user->isPending = true;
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
        PIPC_LOG_DEBUG() << "Received UnregisterUserNotification msg for ProviderId: " << msg.providerId.toString()
                         << "." << std::endl;

        std::lock_guard<std::mutex> lk(registryMutex_);
        auto sdEntry = sdRegistry_.find(msg.providerId);

        utils::String path = PIPC_BASE_DIR + (msg.providerId.toString(socket.getNodeId(), msg.segmentSuffix));

        auto segmentEntry = sdEntry->userSegments.find(path);
        if ((segmentEntry != nullptr) && segmentEntry->segment.hasValue())
        {
            if (!segmentEntry->segment.closeAndUnlink())
            {
                PIPC_LOG_ERROR() << "UnregisterUserNotification: error closeAndUnlink segment of ProviderId: "
                                 << msg.providerId.toString() << " - path: " << path << " - errno: " << errno
                                 << std::endl;
            }
        }
    }

    /**
     * @brief Method that will be called in case of Sync Indication.
     */
    void receiveSyncIndication(SdSocket& socket)
    {
        auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::SyncAcknowledge>();
        static_cast<void>(send(socket, serverMsg));
    }

    /**
     * @brief Method that will be called in case of Start Offer Notification.
     */
    void receiveStartOfferNotification(const sd::ClientMsgs::StartOfferNotification& msg)
    {
        PIPC_LOG_DEBUG() << "Received StartOfferNotification msg for ProviderId " << msg.providerId.toString() << "."
                         << std::endl;

        std::lock_guard<std::mutex> lk(registryMutex_);
        auto sdEntry = sdRegistry_.find(msg.providerId);
        if (sdEntry && sdEntry->state == SdEntry::State::kRegistered && !sdEntry->provider.isOffering)
        {
            sdEntry->provider.isOffering = true;
            sendProviderOnlineNotifications(*sdEntry);
        }
    }

    /**
     * @brief Method that will be called in case of Stop Offer Notification.
     */
    void receiveStopOfferNotification(const sd::ClientMsgs::StopOfferNotification& msg)
    {
        PIPC_LOG_DEBUG() << "Received StopOfferNotification msg for ProviderId " << msg.providerId.toString() << "."
                         << std::endl;

        std::lock_guard<std::mutex> lk(registryMutex_);
        auto sdEntry = sdRegistry_.find(msg.providerId);
        if (sdEntry && sdEntry->state == SdEntry::State::kRegistered && sdEntry->provider.isOffering)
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
    //                      << std::endl;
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
    void processPendingRegistrations(SdEntry& sdEntry)
    {
        auto& provider = sdEntry.provider;
        for (auto user = sdEntry.users.begin(); user != sdEntry.users.end(); user++)
        {
            if (!user->isRegistered || !user->isPending)
            {
                continue;
            }

            auto procSocketEntry = procSocketRegistry_.get({provider.proc, user->proc});
            if (!procSocketEntry)
            {
                PIPC_LOG_FATAL() << "Couldn't allocate proc socket!" << std::endl;
                continue;
            }

            if (provider.segment.hasValue())
            {
                // TODO: Check return value
                provider.segment.addPermissionEntry(user->proc->uid, Permission::kRead);
            }

            for (auto userSegment = sdEntry.userSegments.begin(); userSegment != sdEntry.userSegments.end();
                 userSegment++)
            {
                if (userSegment->proc == user->proc)
                {
                    // TODO: We are setting the permission for all segments that are belonging to a process even
                    // though they are not used. It should be fine, but we need to investigate if there is a
                    // better ways to do this.

                    // TODO: Check return value
                    if (userSegment->segment.hasValue())
                    {
                        userSegment->segment.addPermissionEntry(provider.proc->uid, Permission::kReadWrite);
                    }
                }
            }

            // Send connect messages
            if (procSocketEntry->procs.p0ConnectionState == ProcEntryPair::ConnectionState::kNotConnected
                || procSocketEntry->procs.p1ConnectionState == ProcEntryPair::ConnectionState::kNotConnected)
            {
                // TODO: Get rid of cast
                auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::SocketOnlineNotification>(
                    procSocketEntry->socketId, static_cast<network::NodeId>(0U), ConnectionMode::kStraight);
                auto& connectNotification = serverMsg.payload().get<sd::ServerMsgs::SocketOnlineNotification>();

                // Send the notification to the other process only if the processes from the pair are different
                if (procSocketEntry->procs.p0 != procSocketEntry->procs.p1)
                {
                    // TODO: Check nodeId return value
                    connectNotification.connectionMode = ConnectionMode::kStraight;
                    connectNotification.nodeId         = procSocketEntry->procs.p1->socket.getNodeId();
                    send(procSocketEntry->procs.p0->socket, serverMsg);
                    procSocketEntry->procs.p0ConnectionState = ProcEntryPair::ConnectionState::kConnected;

                    connectNotification.connectionMode = ConnectionMode::kCrossover;
                    connectNotification.nodeId         = procSocketEntry->procs.p0->socket.getNodeId();
                    send(procSocketEntry->procs.p1->socket, serverMsg);
                    procSocketEntry->procs.p1ConnectionState = ProcEntryPair::ConnectionState::kConnected;
                }
                else
                {
                    connectNotification.connectionMode = ConnectionMode::kLoopBack;
                    connectNotification.nodeId         = procSocketEntry->procs.p0->socket.getNodeId();
                    send(procSocketEntry->procs.p0->socket, serverMsg);
                    procSocketEntry->procs.p0ConnectionState = ProcEntryPair::ConnectionState::kConnected;
                    procSocketEntry->procs.p1ConnectionState = ProcEntryPair::ConnectionState::kConnected;
                }
            }
        }
        if (provider.isOffering)
        {
            sendProviderOnlineNotifications(sdEntry);
        }
    }

    /**
     * @brief Helper method to send Provider Online Notifications.
     */
    void sendProviderOnlineNotifications(SdEntry& sdEntry)
    {
        auto serverMsg
            = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::ProviderOnlineNotification>(sdEntry.providerId,
                                                                                         sdEntry.provider.port,
                                                                                         static_cast<ProcSocketId>(0U));
        auto& notif = serverMsg.payload().get<sd::ServerMsgs::ProviderOnlineNotification>();

        for (auto user = sdEntry.users.begin(); user != sdEntry.users.end(); user++)
        {
            if (user->isRegistered && user->isPending)
            {
                auto procSocket = procSocketRegistry_.find({sdEntry.provider.proc, user->proc});
                if (!procSocket)
                {
                    // Silently continue, we have already printed a FATAL message the first time the allocation
                    // of the proc socket has failed
                    continue;
                }
                user->isPending = false;
                notif.socketId  = procSocket->socketId;
                send(user->proc->socket, serverMsg);
            }
        }
    }

    /**
     * @brief Helper method to send Provider Offline Notifications.
     */
    void sendProviderOfflineNotifications(SdEntry& sdEntry)
    {
        auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::ProviderOfflineNotification>(sdEntry.providerId);

        for (auto user = sdEntry.users.begin(); user != sdEntry.users.end(); user++)
        {
            if (user->isRegistered)
            {
                user->isPending = true;
                send(user->proc->socket, serverMsg);
            }
        }
    }

    /**
     * @brief Helper method to create a Provider segment.
     */
    ReturnCode createProviderSegment(const sd::ClientMsgs::RegisterProviderRequest& msg,
                                     SdProviderEntry& provider,
                                     uid_t uid)
    {
        if (msg.segmentSize > 0UL)
        {
            utils::String path = PIPC_BASE_DIR;
            path += msg.providerId.toString();
            PIPC_LOG_DEBUG() << "Provider segment path: " << path << std::endl;
            if (provider.segment.create(path, msg.segmentSize))
            {
                if (!provider.segment.addPermissionEntry(uid, Permission::kReadWrite))
                {
                    PIPC_LOG_FATAL() << "Permission was not added!" << std::endl;
                    return ReturnCode::kSdFailToAddPermission;
                }
            }
            else
            {
                PIPC_LOG_FATAL() << "Segment was not created!" << std::endl;
                return ReturnCode::kPermissionDenied;
            }
        }
        return ReturnCode::kOk;
    }

    /**
     * @brief Helper method to create a User segment.
     */
    ReturnCode createUserSegment(const sd::ClientMsgs::RegisterUserRequest& msg,
                                 SdEntry& entry,
                                 SdUserEntry& user,
                                 network::NodeId nodeId,
                                 uid_t uid)
    {
        if (msg.segmentSize > 0UL)
        {
            utils::String path = PIPC_BASE_DIR + (msg.providerId.toString(nodeId, msg.segmentSuffix));
            PIPC_LOG_DEBUG() << "User segment path: " << path << std::endl;
            bool created;
            auto userSegment = entry.userSegments.get(path, created);
            if (userSegment != nullptr && userSegment->segment.create(path, msg.segmentSize))
            {
                if (!userSegment->segment.addPermissionEntry(uid, Permission::kReadWrite))
                {
                    PIPC_LOG_FATAL() << "Permission was not added!" << std::endl;
                    return ReturnCode::kSdFailToAddPermission;
                }
                if (!created && userSegment->proc != user.proc)
                {
                    PIPC_LOG_FATAL() << "Segment was assigned previously to another process!" << std::endl;
                    return ReturnCode::kPermissionDenied;
                }
                userSegment->proc = user.proc;
            }
            else
            {
                PIPC_LOG_FATAL() << "Segment was not created!" << std::endl;
                return ReturnCode::kPermissionDenied;
            }
        }
        return ReturnCode::kOk;
    }

    /**
     * @brief Helper method to send replies for Provider registration.
     */
    void sendRegisterProviderReply(network::Socket& socket,
                                   SdEntry& entry,
                                   const session::ProviderId& providerId,
                                   const ReturnCode& replyCode)
    {
        auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::RegisterProviderReply>(providerId, replyCode);

        auto sendRet = send(socket, serverMsg);
        if (sendRet == ReturnCode::kOk && replyCode == ReturnCode::kOk)
        {
            processPendingRegistrations(entry);
        }
    }

    /**
     * @brief Helper method to send replies for RegisterUserRequest.
     */
    void sendRegisterUserReply(network::Socket& socket,
                               SdEntry& entry,
                               const session::ProviderId& providerId,
                               const ReturnCode& replyCode)
    {
        auto serverMsg = sd::ServerMsgs::CreateDatagram<sd::ServerMsgs::RegisterUserReply>(providerId, replyCode);

        auto sendRet = send(socket, serverMsg);

        if (sendRet == ReturnCode::kOk && replyCode == ReturnCode::kOk)
        {
            if (entry.state == SdEntry::State::kFree)
            {
                entry.state = SdEntry::State::kReserved;
            }
            else if (entry.state == SdEntry::State::kRegistered)
            {
                processPendingRegistrations(entry);
            }
        }
    }

    /** @brief Process registry. */
    ProcRegistry procRegistry_;
    /** @brief Socket registry. */
    ProcSocketRegistry procSocketRegistry_;
    /** @brief SD registry. */
    SdRegistry sdRegistry_;
    /** @brief The ProcRegServer for handling process registration. */
    proc_reg::Server procRegServer_;
    /**
     * @brief Mutex for registry access.
     *
     * @remark
     * All accesses to the daemon's registries have to happen under exclusive access
     * to prevent data corruption due to race conditions.
     * Note that registry accesses can happen concurrently, since each process is handled
     * by a dedicated listener thread.
     */
    std::mutex registryMutex_;
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_HPP
